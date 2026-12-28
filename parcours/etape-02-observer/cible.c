/* Programme observé par le vérificateur. */
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    char *volatile a = malloc(1234);
    char *volatile b = calloc(3, 411);
    char *volatile c = realloc(a, 4321);

    printf("%d\n", b != NULL && c != NULL && b[0] == 0);
    free(b);
    free(c);
    return 0;
}
