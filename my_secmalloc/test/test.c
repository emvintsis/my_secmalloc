#include <criterion/criterion.h>
#include <stdio.h>
#include "my_secmalloc.private.h"
#include <sys/mman.h>

Test(mmap, simple)
{
    void *ptr = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
    cr_expect(ptr != NULL);
    int res = munmap(ptr, 4096);
    cr_expect(res == 0);
}

Test(arrondir, multiples_de_16)
{
    cr_assert_eq(my_arrondir_16(0), 0);
    cr_assert_eq(my_arrondir_16(1), 16);
    cr_assert_eq(my_arrondir_16(16), 16);
    cr_assert_eq(my_arrondir_16(17), 32);
    cr_assert_eq(my_arrondir_16(SIZE_MAX), 0);
}

Test(init, un_seul_bloc_libre_au_depart)
{
    cr_assert(my_init());
    cr_assert_eq(my_chercher_libre(16), 0);
    cr_assert_eq(my_chercher_libre(MY_TAILLE_DATA), 0);
    cr_assert_eq(my_chercher_libre(MY_TAILLE_DATA + 16), MY_AUCUN);
}

Test(decouper, cree_un_second_bloc)
{
cr_assert(my_init());
cr_assert(my_decouper(0, 32));
cr_assert_eq(my_chercher_libre(32), 0);
cr_assert_eq(my_chercher_libre(48), 1);
cr_assert_eq(my_chercher_libre(MY_TAILLE_DATA - 32), 1);
cr_assert_eq(my_chercher_libre(MY_TAILLE_DATA), MY_AUCUN);
}
Test(decouper, insere_au_milieu)
{
cr_assert(my_init());
cr_assert(my_decouper(0, 64)); /* [64][reste] */
cr_assert(my_decouper(0, 16)); /* [16][48][reste] */
cr_assert_eq(my_chercher_libre(16), 0);
cr_assert_eq(my_chercher_libre(48), 1);
cr_assert_eq(my_chercher_libre(64), 2);
}