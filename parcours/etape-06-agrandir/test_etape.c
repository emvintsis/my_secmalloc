#include <criterion/criterion.h>
#include <stdint.h>
#include <string.h>
#include "my_secmalloc.private.h"

#define NB 10000
#define TAILLE 100
#define GRAND ((size_t) 10 * 1024 * 1024)

Test(etape6, des_milliers_de_blocs_gardent_leur_contenu)
{
    static unsigned char *blocs[NB];
    for (size_t i = 0; i < NB; i++)
    {
        blocs[i] = my_malloc(TAILLE);
        cr_assert_not_null(blocs[i], "échec au bloc %zu", i);
        memset(blocs[i], (int) (i % 251), TAILLE);
    }
    for (size_t i = 0; i < NB; i++)
    {
        cr_assert_eq(blocs[i][0], i % 251, "bloc %zu écrasé", i);
        cr_assert_eq(blocs[i][TAILLE - 1], i % 251, "bloc %zu écrasé", i);
        my_free(blocs[i]);
    }
    for (int e = 0; e < MY_ERR_NB; e++)
    {
        cr_assert_eq(my_nb_erreurs((my_erreur_t) e), 0);
    }
}

Test(etape6, un_bloc_de_10_mio)
{
    unsigned char *petit = my_malloc(16);
    cr_assert_not_null(petit);
    memset(petit, 0x11, 16);
    unsigned char *grand = my_malloc(GRAND);
    cr_assert_not_null(grand);
    memset(grand, 0x22, GRAND);
    cr_assert_eq(petit[15], 0x11);
    my_free(grand);
    my_free(petit);
    cr_assert_eq(my_nb_erreurs(MY_ERR_OVERFLOW), 0);
}

Test(etape6, survit_a_un_agrandissement_refuse)
{
    unsigned char *p = my_malloc(16);
    cr_assert_not_null(p);
    p[0] = 0x33;
    cr_assert_null(my_malloc(SIZE_MAX / 2));
    cr_assert_eq(p[0], 0x33);
    cr_assert_not_null(my_malloc(GRAND));
    my_free(p);
    cr_assert_eq(my_nb_erreurs(MY_ERR_POINTEUR_INCONNU), 0);
}
