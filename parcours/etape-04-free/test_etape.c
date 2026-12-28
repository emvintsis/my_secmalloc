#include <criterion/criterion.h>
#include <string.h>
#include "my_secmalloc.private.h"

static size_t total_erreurs(void)
{
    size_t total = 0;
    for (int e = 0; e < MY_ERR_NB; e++)
    {
        total += my_nb_erreurs((my_erreur_t) e);
    }
    return total;
}

Test(etape4, un_usage_correct_ne_signale_rien)
{
    void *p = my_malloc(10);
    void *q = my_malloc(20);
    cr_assert_not_null(p);
    cr_assert_not_null(q);
    my_free(p);
    my_free(q);
    my_free(NULL);
    cr_assert_eq(total_erreurs(), 0);
}

Test(etape4, signale_un_pointeur_inconnu)
{
    int local = 0;
    char *p = my_malloc(64);
    cr_assert_not_null(p);
    my_free(&local);
    cr_assert_eq(my_nb_erreurs(MY_ERR_POINTEUR_INCONNU), 1);
    my_free(p + 16);
    cr_assert_eq(my_nb_erreurs(MY_ERR_POINTEUR_INCONNU), 2);
}

Test(etape4, un_free_avant_tout_malloc_ne_plante_pas)
{
    int local = 0;
    my_free(&local);
    cr_assert_eq(my_nb_erreurs(MY_ERR_POINTEUR_INCONNU), 1);
}

Test(etape4, signale_un_double_free)
{
    void *avant = my_malloc(32);
    void *p = my_malloc(32);
    void *apres = my_malloc(32);
    my_free(p);
    cr_assert_eq(total_erreurs(), 0);
    my_free(p);
    cr_assert_eq(my_nb_erreurs(MY_ERR_DOUBLE_FREE), 1);
    my_free(avant);
    my_free(apres);
    cr_assert_eq(total_erreurs(), 1);
}

/* Après fusion, le bloc n'existe plus : l'erreur peut changer de nom,
 * mais elle ne doit jamais passer inaperçue. */
Test(etape4, signale_un_double_free_apres_fusion)
{
    void *a = my_malloc(32);
    void *b = my_malloc(32);
    void *garde = my_malloc(32);
    cr_assert_not_null(garde);
    my_free(a);
    my_free(b);
    my_free(b);
    cr_assert_eq(total_erreurs(), 1);
}

Test(etape4, reutilise_un_bloc_libre)
{
    void *p = my_malloc(64);
    void *garde = my_malloc(16);
    cr_assert_not_null(garde);
    my_free(p);
    cr_assert_eq(my_malloc(64), p);
}

Test(etape4, ne_s_epuise_pas)
{
    for (int i = 0; i < 100000; i++)
    {
        void *p = my_malloc(1000);
        cr_assert_not_null(p, "échec au tour %d", i);
        my_free(p);
    }
}

Test(etape4, decoupe_un_grand_bloc_libre)
{
    char *grand = my_malloc(1000);
    void *garde = my_malloc(16);
    cr_assert_not_null(garde);
    my_free(grand);
    char *a = my_malloc(16);
    char *b = my_malloc(16);
    cr_assert_eq(a, grand);
    cr_assert(b > a && b < grand + 1000, "le reste du grand bloc est perdu");
}

Test(etape4, fusionne_dans_tous_les_ordres)
{
    static const int ORDRES[6][3] = {
        {0, 1, 2}, {0, 2, 1}, {1, 0, 2}, {1, 2, 0}, {2, 0, 1}, {2, 1, 0}};
    for (int o = 0; o < 6; o++)
    {
        void *blocs[3];
        for (int i = 0; i < 3; i++)
        {
            blocs[i] = my_malloc(64);
            cr_assert_not_null(blocs[i]);
        }
        void *garde = my_malloc(16);
        for (int i = 0; i < 3; i++)
        {
            my_free(blocs[ORDRES[o][i]]);
        }
        void *grand = my_malloc(192);
        cr_assert_eq(grand, blocs[0], "pas de fusion dans l'ordre %d %d %d",
                     ORDRES[o][0], ORDRES[o][1], ORDRES[o][2]);
        my_free(grand);
        my_free(garde);
    }
    cr_assert_eq(total_erreurs(), 0);
}
