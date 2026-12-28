#include <criterion/criterion.h>
#include <string.h>
#include "my_secmalloc.private.h"

/* Modifie à coup sûr l'octet visé, quelle que soit sa valeur. */
static void alterer(unsigned char *octet)
{
    *(volatile unsigned char *) octet ^= 0xFF;
}

Test(etape5, un_bloc_rempli_exactement_est_valide)
{
    for (size_t n = 0; n <= 64; n++)
    {
        void *p = my_malloc(n);
        cr_assert_not_null(p);
        memset(p, 0xAA, n);
        my_free(p);
    }
    cr_assert_eq(my_nb_erreurs(MY_ERR_OVERFLOW), 0);
}

Test(etape5, detecte_un_depassement_d_un_octet)
{
    for (size_t n = 1; n <= 64; n++)
    {
        unsigned char *p = my_malloc(n);
        cr_assert_not_null(p);
        alterer(p + n);
        my_free(p);
        cr_assert_eq(my_nb_erreurs(MY_ERR_OVERFLOW), n, "taille %zu non détectée", n);
    }
}

Test(etape5, detecte_un_depassement_apres_reutilisation)
{
    void *grand = my_malloc(100);
    void *garde = my_malloc(16);
    cr_assert_not_null(garde);
    my_free(grand);
    unsigned char *petit = my_malloc(10);
    cr_assert_eq((void *) petit, grand);
    alterer(petit + 10);
    my_free(petit);
    cr_assert_eq(my_nb_erreurs(MY_ERR_OVERFLOW), 1);
}

Test(etape5, l_allocateur_survit_a_un_depassement)
{
    unsigned char *p = my_malloc(24);
    unsigned char *voisin = my_malloc(24);
    cr_assert_not_null(voisin);
    memset(voisin, 0x55, 24);
    alterer(p + 24);
    my_free(p);
    cr_assert_eq(my_nb_erreurs(MY_ERR_OVERFLOW), 1);
    cr_assert_eq(voisin[0], 0x55);
    my_free(voisin);
    cr_assert_not_null(my_malloc(100));
    cr_assert_eq(my_nb_erreurs(MY_ERR_OVERFLOW), 1);
}
