#ifndef _SECMALLOC_PRIVATE_H
#define _SECMALLOC_PRIVATE_H

#include "my_secmalloc.h"

// sentez vous libre de modifier ce header comme vous le souhaitez

#include <stdbool.h>
#include <stdint.h>
#define MY_TAILLE_DATA ((size_t)65536)
#define MY_TAILLE_META ((size_t)4096)
#define MY_AUCUN SIZE_MAX /* « aucune ligne ne convient » */
typedef enum
{
    MY_LIBRE,
    MY_OCCUPE
} my_etat_t;
typedef struct
{
    unsigned char *ptr;
    size_t capacite;
    size_t demandee;
    my_etat_t etat;
} my_desc_t;
size_t my_arrondir_16(size_t n);
bool my_init(void);
size_t my_chercher_libre(size_t capacite);
bool my_decouper(size_t i, size_t capacite);

void *my_malloc(size_t size);
void my_free(void *ptr);
void *my_calloc(size_t nmemb, size_t size);
void *my_realloc(void *ptr, size_t size);

#endif
