#include "outils.h"
#include <limits.h>
#include <stdint.h>

size_t align16(size_t n)
{
    /* TODO : exercice 2 */
    if (n >= SSIZE_MAX) return 0;

    while(n % 16 != 0) n++;


    return n;
}

bool est_aligne16(const void *ptr)
{
    /* TODO : exercice 2, après avoir écrit les tests */
    uintptr_t converted = (uintptr_t) ptr;
    
    return ((unsigned int)converted % 16 == 0) ? true : false;
}
