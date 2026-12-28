/* Exercice 1 : remplace chaque 0 par ta prédiction, sans exécuter de code.
 * Linux 64 bits, pages de 4096 octets. */
#ifndef PREDICTIONS_H
#define PREDICTIONS_H

#include <stddef.h>

struct s1 { char a; int b; char c; }; // char avant int donc padding de 3 pour que int commence au 5eme octet 
struct s2 { size_t a; char b; char c; }; // fait 10 mais doit etre un multiple du plus gros type soit 8
struct s3 { void *a; size_t b; int c; };
struct s4 { char a[3]; short b; };

#define SIZEOF_S1 12
#define SIZEOF_S2 16
#define SIZEOF_S3 24
#define SIZEOF_S4 6

/* Indice du premier octet dont l'écriture plante, après un mmap de N octets
 * (on suppose que rien n'est projeté juste après). */
#define PLANTE_APRES_100 4096 // le programme ne plante jamais si on ecrit pas  apres la page (par pages de 4096)
#define PLANTE_APRES_4096 4096
#define PLANTE_APRES_4097 8192

#endif
