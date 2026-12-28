#include <criterion/criterion.h>
#include <stdint.h>
#include <string.h>
#include "my_secmalloc.private.h"

static void alterer(unsigned char *octet)
{
    *(volatile unsigned char *) octet ^= 0xFF;
}

static void remplir(unsigned char *p, size_t n)
{
    for (size_t i = 0; i < n; i++)
    {
        p[i] = (unsigned char) (i % 251);
    }
}

static void verifier(const unsigned char *p, size_t n)
{
    for (size_t i = 0; i < n; i++)
    {
        cr_assert_eq(p[i], i % 251, "octet %zu perdu", i);
    }
}

Test(calloc, met_a_zero_un_bloc_reutilise)
{
    void *sale = my_malloc(400);
    void *garde = my_malloc(16);
    cr_assert_not_null(garde);
    memset(sale, 0xFF, 400);
    my_free(sale);
    unsigned char *p = my_calloc(100, 4);
    cr_assert_eq((void *) p, sale);
    for (size_t i = 0; i < 400; i++)
    {
        cr_assert_eq(p[i], 0);
    }
}

Test(calloc, refuse_un_debordement_d_entier)
{
    cr_assert_not_null(my_calloc(1, 1));
    cr_assert_null(my_calloc(SIZE_MAX, 2));
    cr_assert_null(my_calloc(SIZE_MAX / 2 + 2, 2));
    cr_assert_null(my_calloc(2, SIZE_MAX / 2 + 2));
}

Test(calloc, accepte_zero)
{
    my_free(my_calloc(0, 8));
    my_free(my_calloc(8, 0));
    cr_assert_not_null(my_calloc(1, 8));
    cr_assert_eq(my_nb_erreurs(MY_ERR_POINTEUR_INCONNU), 0);
}

Test(realloc, null_equivaut_a_malloc)
{
    unsigned char *p = my_realloc(NULL, 50);
    cr_assert_not_null(p);
    remplir(p, 50);
    my_free(p);
    cr_assert_eq(my_nb_erreurs(MY_ERR_OVERFLOW), 0);
}

Test(realloc, agrandir_conserve_le_contenu)
{
    unsigned char *p = my_malloc(100);
    void *garde = my_malloc(16);
    cr_assert_not_null(garde);
    remplir(p, 100);
    p = my_realloc(p, 100000);
    cr_assert_not_null(p);
    verifier(p, 100);
    remplir(p, 100000);
    my_free(p);
    cr_assert_eq(my_nb_erreurs(MY_ERR_OVERFLOW), 0);
}

Test(realloc, reduire_deplace_le_canari)
{
    unsigned char *p = my_malloc(100);
    cr_assert_not_null(p);
    remplir(p, 100);
    p = my_realloc(p, 10);
    cr_assert_not_null(p);
    verifier(p, 10);
    alterer(p + 10);
    my_free(p);
    cr_assert_eq(my_nb_erreurs(MY_ERR_OVERFLOW), 1);
}

Test(realloc, un_echec_laisse_l_ancien_bloc_intact)
{
    unsigned char *p = my_malloc(100);
    cr_assert_not_null(p);
    remplir(p, 100);
    cr_assert_null(my_realloc(p, SIZE_MAX));
    cr_assert_null(my_realloc(p, SIZE_MAX / 2));
    verifier(p, 100);
    my_free(p);
    cr_assert_eq(my_nb_erreurs(MY_ERR_POINTEUR_INCONNU), 0);
    cr_assert_eq(my_nb_erreurs(MY_ERR_DOUBLE_FREE), 0);
}

Test(realloc, detecte_un_depassement)
{
    unsigned char *p = my_malloc(40);
    cr_assert_not_null(p);
    alterer(p + 40);
    p = my_realloc(p, 4000);
    cr_assert_eq(my_nb_erreurs(MY_ERR_OVERFLOW), 1);
}

Test(realloc, refuse_un_pointeur_inconnu)
{
    int local = 0;
    cr_assert_null(my_realloc(&local, 10));
    cr_assert_eq(my_nb_erreurs(MY_ERR_POINTEUR_INCONNU), 1);
}
