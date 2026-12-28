#ifndef ARENE_H
#define ARENE_H

#include <stdbool.h>
#include <stddef.h>

#define TAILLE_PAGE ((size_t) 4096)

typedef struct
{
    unsigned char *base; /* début de la zone obtenue par mmap */
    size_t taille;       /* taille de la zone, multiple de TAILLE_PAGE */
    size_t utilise;      /* nombre d'octets déjà distribués */
} arene_t;

/* Arrondit n au multiple de TAILLE_PAGE supérieur.
 * Renvoie 0 si le résultat ne tient pas dans un size_t. */
size_t arrondir_page(size_t n);

/* Réserve au moins taille octets avec mmap. Renvoie false en cas d'échec
 * ou si taille vaut 0. */
bool arene_creer(arene_t *arene, size_t taille);

/* Distribue n octets alignés sur 16, ou NULL s'il n'y a plus la place. */
void *arene_prendre(arene_t *arene, size_t n);

/* Rend la zone au système et remet tous les champs à zéro. */
void arene_detruire(arene_t *arene);

#endif
