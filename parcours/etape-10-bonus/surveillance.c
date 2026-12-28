/* Déborde, puis se termine sans free ni destructeur : seul un thread de
 * surveillance peut signaler l'erreur. */
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    (void) argv;
    unsigned char *p = malloc(40);
    if (p == NULL)
    {
        return 1;
    }
    if (argc > 1)
    {
        *(volatile unsigned char *) (p + 40) ^= 0xFF;
    }
    sleep(2);
    _exit(0);
}
