#include <criterion/criterion.h>
#include <stdint.h>
#include "outils.h"

Test(align16, arrondit_au_multiple_superieur)
{
    cr_assert_eq(align16(1), 16);
    cr_assert_eq(align16(17), 32);
}

Test(align16, garde_un_multiple_de_16)
{
    cr_assert_eq(align16(0), 0);
    cr_assert_eq(align16(16), 16);
}

Test(align16, renvoie_0_en_cas_de_debordement)
{
    cr_assert_eq(align16(SIZE_MAX), 0);
}

/* TODO : exercice 2, écris ici tes tests pour est_aligne16 */

Test(est_aligne16, accepte_un_multiple_de_16) {
    cr_assert_eq(est_aligne16((void*)4096), true);
    cr_assert_eq(est_aligne16((void*)4097), false);
    cr_assert_eq(est_aligne16((void*)4104), false);
}