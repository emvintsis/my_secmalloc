#define _GNU_SOURCE
#include "arene.h"
#include <sys/mman.h>
#include <stdint.h>

/* Quand tu utilises un paramètre, supprime sa ligne "(void) ...;" :
 * elle sert seulement à éviter un avertissement. */

size_t arrondir_page(size_t n)
{
    /* TODO : arrondir n au multiple de TAILLE_PAGE supérieur.
     * Exemples : 0 -> 0, 1 -> 4096, 4096 -> 4096, 4097 -> 8192.
     *
     * Indice : combien de pages faut-il pour n octets ?
     *          La division entière en C arrondit vers le bas.
     * Piège  : au-delà de SIZE_MAX (<stdint.h>), un size_t repart à 0 sans
     *          erreur. Vérifie AVANT d'additionner, et renvoie 0 si le
     *          résultat ne tient pas. */
    
    if (n == 0) return n;
    if (n > SIZE_MAX - 4095) return 0;
    while (n % 4096 != 0)
    {
        n++;
    }
    
    
    return n;
}

bool arene_creer(arene_t *arene, size_t taille)
{
    /* TODO 1 : calculer la taille en pages entières.
     *          Quelles tailles refuser avant même d'appeler mmap ?
     *
     * TODO 2 : obtenir la zone avec mmap.
     *          Voir "man mmap" : PROT_READ, PROT_WRITE, MAP_PRIVATE,
     *          MAP_ANONYMOUS.
     *
     * TODO 3 : vérifier que mmap a réussi.
     *          Piège : en cas d'échec, il ne renvoie pas NULL
     *          (section RETURN VALUE du man).
     *
     * TODO 4 : remplir base, taille et utilise, puis renvoyer true.
     *          Combien d'octets sont distribués au départ ? */
    size_t taille_arrondie = arrondir_page(taille);
    if (taille_arrondie == 0) return false;

    void *zone = mmap(NULL, taille_arrondie, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (zone == MAP_FAILED) return false;
    arene->base = zone;
    arene->taille = taille_arrondie;
    arene->utilise = 0;
    return true;;
}

void *arene_prendre(arene_t *arene, size_t n)
{
    /* base
     *  | déjà distribué | libre ...            |
     *  0             utilise                 taille
     *
     * TODO 1 : trouver où commence le bloc : un multiple de 16.
     *          base en est déjà un, occupe-toi seulement de la position
     *          dans la zone.
     *
     * TODO 2 : vérifier qu'il reste assez de place, sinon renvoyer NULL.
     *          Piège : si n vaut SIZE_MAX, "utilise + n" déborde.
     *          Compare plutôt n à la place restante.
     *
     * TODO 3 : avancer utilise, puis renvoyer l'adresse du DÉBUT du bloc. */
    size_t debut_bloc = arene->utilise;
    if (debut_bloc != 0 || debut_bloc % 16 != 0) {
        while (debut_bloc % 16 != 0) debut_bloc++;
    }
    if (n > arene->taille - debut_bloc) return NULL;
    
    arene->utilise = debut_bloc + n;
    return arene->base + debut_bloc;

}

void arene_detruire(arene_t *arene)
{
    /* TODO 1 : rendre la zone au système (man munmap).
     *          Il a besoin de l'adresse et de la taille.
     *
     * TODO 2 : remettre les trois champs à zéro.
     *          Pourquoi faut-il le faire après munmap, et pas avant ? */
    munmap(arene->base, arene->taille);
    arene->base = 0;
    arene->taille = 0;
    arene->utilise = 0;
}
