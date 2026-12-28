#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdio.h>
#include <unistd.h>

static void *(*real_malloc)(size_t) = NULL;
static int in_hook = 0;

void *malloc(size_t size)
{
    if (!real_malloc)
        real_malloc = dlsym(RTLD_NEXT, "malloc");

    if (in_hook) /* appel interne : on ne trace pas */
        return real_malloc(size);

    in_hook = 1;
    char buf[128];
    int n = snprintf(buf, sizeof buf, "malloc(%zu) -> vrai malloc %p\n",
                     size, (void *)real_malloc);
    write(STDOUT_FILENO, buf, n);
    void *p = real_malloc(size);
    in_hook = 0;
    return p;
}

size_t align16(size_t n)
{
    while (n % 16 != 0)
        n++;
    return n;
}

int main(void)
{
    int alligne = align16(50);
    printf("%d", alligne);
    return 0;
}
