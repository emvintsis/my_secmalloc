#include <criterion/criterion.h>
#include <stdint.h>
#include <string.h>
#include "my_secmalloc.private.h"

Test(etape3, renvoie_une_zone_utilisable)
{
    unsigned char *p = my_malloc(100);
    cr_assert_not_null(p);
    memset(p, 0x42, 100);
    cr_assert_eq(p[99], 0x42);
}

Test(etape3, aligne_toujours_sur_16)
{
    for (size_t n = 1; n <= 64; n++)
    {
        void *p = my_malloc(n);
        cr_assert_not_null(p);
        cr_assert_eq((uintptr_t) p % 16, 0, "malloc(%zu) mal aligné", n);
    }
}

Test(etape3, les_blocs_ne_se_chevauchent_pas)
{
    unsigned char *blocs[50];
    for (size_t i = 0; i < 50; i++)
    {
        blocs[i] = my_malloc(i + 1);
        cr_assert_not_null(blocs[i]);
        memset(blocs[i], (int) i, i + 1);
    }
    for (size_t i = 0; i < 50; i++)
    {
        for (size_t j = 0; j <= i; j++)
        {
            cr_assert_eq(blocs[i][j], i, "bloc %zu écrasé", i);
        }
    }
}

Test(etape3, les_blocs_partagent_un_pool)
{
    uintptr_t a = (uintptr_t) my_malloc(32);
    uintptr_t b = (uintptr_t) my_malloc(32);
    cr_assert_neq(a, 0);
    cr_assert_neq(b, 0);
    cr_assert_lt(a > b ? a - b : b - a, 4096, "un mmap par bloc ?");
}

Test(etape3, refuse_les_tailles_impossibles)
{
    cr_assert_not_null(my_malloc(16));
    cr_assert_null(my_malloc(SIZE_MAX));
    cr_assert_null(my_malloc(SIZE_MAX - 15));
    cr_assert_null(my_malloc(SIZE_MAX / 2));
    cr_assert_not_null(my_malloc(16), "un échec ne doit pas casser la suite");
}

Test(etape3, malloc_0_donne_des_pointeurs_distincts)
{
    void *p = my_malloc(0);
    void *q = my_malloc(0);
    cr_assert_not_null(p);
    cr_assert_not_null(q);
    cr_assert_neq(p, q);
}
