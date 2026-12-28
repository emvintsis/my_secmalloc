/* Affiche l'octet qui suit le bloc, et les 3 suivants : le début du canari. */
#include <stdio.h>
#include "my_secmalloc.private.h"

int main(void)
{
    const volatile unsigned char *p = my_malloc(16);
    if (p == NULL)
    {
        return 1;
    }
    printf("%02x%02x%02x%02x\n", p[16], p[17], p[18], p[19]);
    return 0;
}
