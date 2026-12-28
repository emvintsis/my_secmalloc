/* Commet volontairement une erreur de chaque type. Les adresses sont écrites
 * sur la sortie standard pour être comparées au rapport. */
#include <stdio.h>
#include "my_secmalloc.private.h"

int main(void)
{
    unsigned char *a = my_malloc(1234);
    unsigned char *b = my_calloc(1, 777);
    void *garde = my_malloc(16);
    void *fuite = my_malloc(5555);

    if (a == NULL || b == NULL || garde == NULL || fuite == NULL)
    {
        return 1;
    }
    printf("malloc 1234 %p\n", (void *) a);
    printf("calloc 777 %p\n", (void *) b);
    b = my_realloc(b, 3210);
    printf("realloc 3210 %p\n", (void *) b);
    printf("fuite 5555 %p\n", fuite);

    *(volatile unsigned char *) (a + 1234) ^= 0xFF;
    printf("overflow - %p\n", (void *) a);
    my_free(a);

    void *c = my_malloc(16);
    void *garde2 = my_malloc(16);
    my_free(c);
    my_free(c);
    my_free(garde2);
    my_free(garde);
    my_free(b);
    return 0;
}
