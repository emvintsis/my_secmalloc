#include <criterion/criterion.h>
#include <signal.h>
#include <stdint.h>
#include <string.h>
#include "arene.h"

Test(arrondir_page, cas_normaux)
{
    cr_assert_eq(arrondir_page(0), 0);
    cr_assert_eq(arrondir_page(1), 4096);
    cr_assert_eq(arrondir_page(4096), 4096);
    cr_assert_eq(arrondir_page(4097), 8192);
}

Test(arrondir_page, renvoie_0_en_cas_de_debordement)
{
    cr_assert_eq(arrondir_page(SIZE_MAX), 0);
}

Test(arrondir_page, accepte_le_plus_grand_multiple)
{
    size_t max = SIZE_MAX - 4095;
    cr_assert_eq(arrondir_page(max), max);
    cr_assert_eq(arrondir_page(max + 1), 0);
}

Test(arene, creer_reserve_des_pages_entieres)
{
    arene_t a = {0};
    cr_assert(arene_creer(&a, 5000));
    cr_assert_not_null(a.base);
    cr_assert_eq(a.taille, 8192);
    cr_assert_eq(a.utilise, 0);
    memset(a.base, 0x42, a.taille);
    arene_detruire(&a);
}

Test(arene, creer_refuse_les_tailles_impossibles)
{
    arene_t a = {0};
    cr_assert(arene_creer(&a, 100));
    arene_detruire(&a);
    cr_assert_not(arene_creer(&a, 0));
    cr_assert_not(arene_creer(&a, SIZE_MAX));
    cr_assert_not(arene_creer(&a, SIZE_MAX / 2));
}

Test(arene, prendre_donne_des_blocs_alignes_et_disjoints)
{
    arene_t a = {0};
    cr_assert(arene_creer(&a, 4096));
    unsigned char *p = arene_prendre(&a, 5);
    unsigned char *q = arene_prendre(&a, 20);
    unsigned char *r = arene_prendre(&a, 1);
    cr_assert_not_null(p);
    cr_assert_not_null(q);
    cr_assert_not_null(r);
    cr_assert_eq((uintptr_t) p % 16, 0);
    cr_assert_eq((uintptr_t) q % 16, 0);
    cr_assert_eq((uintptr_t) r % 16, 0);
    cr_assert(q >= p + 5);
    cr_assert(r >= q + 20);
}

Test(arene, prendre_echoue_quand_l_arene_est_pleine)
{
    arene_t a = {0};
    cr_assert(arene_creer(&a, 4096));
    cr_assert_null(arene_prendre(&a, 4097));
    cr_assert_null(arene_prendre(&a, SIZE_MAX));
    cr_assert_not_null(arene_prendre(&a, 4096));
    cr_assert_null(arene_prendre(&a, 1));
}

Test(arene, detruire_remet_les_champs_a_zero)
{
    arene_t a = {0};
    cr_assert(arene_creer(&a, 4096));
    arene_detruire(&a);
    cr_assert_null(a.base);
    cr_assert_eq(a.taille, 0);
    cr_assert_eq(a.utilise, 0);
}

Test(arene, detruire_rend_la_memoire, .signal = SIGSEGV)
{
    arene_t a = {0};
    if (!arene_creer(&a, 4096))
    {
        return;
    }
    volatile unsigned char *base = a.base;
    arene_detruire(&a);
    base[0] = 1;
}
