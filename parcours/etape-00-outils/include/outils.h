#ifndef OUTILS_H
#define OUTILS_H

#include <stdbool.h>
#include <stddef.h>

/* Arrondit n au multiple de 16 supérieur. Renvoie 0 si le résultat
 * ne tient pas dans un size_t. */
size_t align16(size_t n);

/* Indique si l'adresse ptr est un multiple de 16. */
bool est_aligne16(const void *ptr);

void modif(void);

#endif
