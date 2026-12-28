/* Observe les allocations d'un programme, sans les modifier.
 * Exercice d'observation : ce code ne doit PAS finir dans ton rendu. */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <unistd.h>

/* VUE D'ENSEMBLE
 *
 *   programme  --->  TON malloc  --->  le vrai malloc (libc)
 *                        |
 *                        +--->  écrit une ligne de trace
 *
 * Tes fonctions n'allouent rien elles-mêmes. Elles transmettent la demande à
 * la vraie fonction, notent ce qui s'est passé, puis rendent le résultat.
 * Le programme ne doit voir aucune différence.
 *
 * Ordre conseillé : tracer, malloc, puis essaie avant de continuer :
 *     make && LD_PRELOAD=./observateur.so ./cible
 * Vérification finale : ./verifier.sh */

#define TAILLE_LIGNE 256

/* Écrit une ligne sur la sortie d'erreur, sans jamais allouer.
 * S'utilise comme printf : tracer("bonjour %d\n", 42); */
static void tracer(const char *format, ...) // ... = on peut passer n'importe quel nombre d'arguments de n'importe quel type
{
    /* TODO 1
     *
     * Comportement :
     *   - fabrique le texte dans un tableau local de TAILLE_LIGNE octets ;
     *   - l'envoie en une seule fois sur la sortie d'erreur ;
     *   - n'utilise ni printf ni fprintf : ils peuvent appeler malloc, donc
     *     ton malloc, qui rappellerait tracer, et ainsi de suite sans fin.
     *
     * Étapes :
     *   a) écrire le texte dans le tableau avec vsnprintf. La leçon (partie 3)
     *      montre comment lui passer les "..." ;
     *   b) calculer combien d'octets envoyer ;
     *   c) les envoyer avec write (man 2 write). Quel est le numéro de la
     *      sortie d'erreur ?
     *
     * Cas à gérer pour b), selon la valeur renvoyée par vsnprintf :
     *   - négative       : erreur, ne rien écrire ;
     *   - 40             : le texte tient, envoyer 40 octets ;
     *   - 300            : le texte a été coupé. Le tableau n'a que 256 octets,
     *                      dont un '\0' final. Combien en envoyer au maximum ?
     *
     * Piège : envoyer 300 octets lirait au-delà du tableau. */

    char ligne[TAILLE_LIGNE];
    va_list args; // curseur qui pointe sur les args sans nom

    va_start(args, format); // place le curseur juste apres le dernier param nomme

    int n = vsnprintf(ligne, TAILLE_LIGNE, format, args);

    va_end(args);
    if (n < 0)
        return;
    if (n > TAILLE_LIGNE)
        n = TAILLE_LIGNE;

    write(2, ligne, n);
}

/* TODO 2 : malloc
 *
 * Signature : la même que dans "man 3 malloc". Surtout pas de static : la
 *             fonction doit être visible pour remplacer celle de la libc.
 *
 * Comportement :
 *   - au premier appel, cherche le vrai malloc avec dlsym et garde son adresse
 *     pour les appels suivants (même principe que vrai_strlen, partie 2) ;
 *   - appelle le vrai malloc avec la taille reçue ;
 *   - écrit la trace, qui se termine par un retour à la ligne ;
 *   - renvoie exactement l'adresse obtenue.
 * 
 *
 * Trace : malloc(1234) = 0x55d0c2a012a0
 *
 * Indices :
 *   - la trace contient le résultat : dans quel ordre faut-il appeler le vrai
 *     malloc et tracer ?
 *   - formats de printf : %zu pour un size_t, %p pour une adresse.
 *
 * Piège : si tu écris malloc(...) dans ta fonction, c'est elle-même que tu
 *         appelles. Passe toujours par ton pointeur de fonction. */

void *malloc(size_t size) {
    static void* (*vrai_malloc)(size_t size) = NULL; // je reprends la signature du vrai malloc
    if (vrai_malloc == NULL)
        vrai_malloc = dlsym(RTLD_NEXT, "malloc"); // je vais chercher le vrai malloc dans la prochaine lib
    void *result = vrai_malloc(size);
    tracer("malloc(%zu) = %p\n", size, result); // affiche l'adresse du malloc
    return result;
}


/* TODO 3 : free
 *
 * Comportement :
 *   - cherche le vrai free au premier appel ;
 *   - écrit la trace, puis libère le bloc avec le vrai free ;
 *   - ne renvoie rien.
 *
 * Trace : free(0x55d0c2a012a0)
 *
 * Cas particulier : free(NULL) est permis. Transmets-le comme les autres.
 *                   %p affiche alors "(nil)", c'est normal. */

void free(void *p) {
    static void (*vrai_free)(void* p) = NULL;
    if (vrai_free == NULL)
        vrai_free = dlsym(RTLD_NEXT, "free");
    tracer("free(%p)\n", p);

    vrai_free(p);
}

/* TODO 4 : calloc
 *
 * Rappel : calloc(3, 411) demande 3 éléments de 411 octets, mis à zéro.
 *
 * Comportement :
 *   - cherche le vrai calloc au premier appel ;
 *   - lui transmet les DEUX nombres séparément, sans les multiplier ;
 *   - écrit la trace et renvoie l'adresse obtenue.
 *
 * Trace : calloc(3, 411) = 0x55d0c2a01780
 *         (une virgule puis une espace entre les deux nombres)
 *
 * Piège : appeler le vrai malloc à la place ne suffit pas. Que manquerait-il
 *         au bloc ? cible.c le vérifie. */

void *calloc(size_t n, size_t size) {
    static void* (*vrai_calloc)(size_t n, size_t size) = NULL;
    if (vrai_calloc == NULL)
        vrai_calloc = dlsym(RTLD_NEXT, "calloc");
    void *res = vrai_calloc(n, size);
    tracer("calloc(%zu, %zu) = %p\n", n, size, res);
    return res;
}


/* TODO 5 : realloc
 *
 * Rappel : realloc(p, 4321) change la taille du bloc p. Le bloc peut être
 *          déplacé : la nouvelle adresse n'est pas toujours l'ancienne.
 *
 * Comportement :
 *   - cherche le vrai realloc au premier appel ;
 *   - lui transmet l'ancienne adresse et la nouvelle taille ;
 *   - écrit la trace et renvoie la NOUVELLE adresse.
 *
 * Trace : realloc(0x55d0c2a012a0, 4321) = 0x55d0c2a01c10
 *                 ancienne adresse        nouvelle adresse
 *
 * Cas particulier : realloc(NULL, n) est permis. Transmets-le tel quel. */

void *realloc(void *p, size_t size) {
    static void* (*vrai_realloc)(void *p, size_t size) = NULL;
    if (vrai_realloc == NULL)
        vrai_realloc = dlsym(RTLD_NEXT, "realloc");
    
    void *res = vrai_realloc(p, size);
    tracer("realloc(%p, %zu) = %p\n", p, size, res);
    return res;
    
}

// en gros mon programme est place entre la cible et la libc
// ca va me permettre de faire comme un mitm pour tracer l'alloc