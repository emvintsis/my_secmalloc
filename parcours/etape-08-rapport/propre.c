/* N'utilise l'allocateur que correctement. */
#include "my_secmalloc.private.h"

int main(void)
{
    void *p = my_malloc(4242);
    my_free(p);
    return p == NULL;
}
