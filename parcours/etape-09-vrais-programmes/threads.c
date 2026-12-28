/* Plusieurs threads allouent, redimensionnent et libèrent en même temps. */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NB_THREADS 8
#define NB_TOURS 3000
#define NB_BLOCS 16

static int verifier(const unsigned char *p, size_t n, unsigned char motif)
{
    for (size_t i = 0; i < n; i++)
    {
        if (p[i] != motif)
        {
            return 0;
        }
    }
    return 1;
}

static void *travailler(void *arg)
{
    unsigned char motif = (unsigned char) ((size_t) arg + 1);
    unsigned int graine = motif;
    unsigned char *blocs[NB_BLOCS] = {0};
    size_t tailles[NB_BLOCS] = {0};

    for (int t = 0; t < NB_TOURS; t++)
    {
        size_t i = (size_t) rand_r(&graine) % NB_BLOCS;
        size_t n = (size_t) rand_r(&graine) % 500 + 1;
        if (!verifier(blocs[i], tailles[i], motif))
        {
            return "corruption";
        }
        if (n % 3 == 0)
        {
            free(blocs[i]);
            blocs[i] = NULL;
            tailles[i] = 0;
            continue;
        }
        unsigned char *p = realloc(blocs[i], n);
        if (p == NULL)
        {
            return "échec d'allocation";
        }
        memset(p, motif, n);
        blocs[i] = p;
        tailles[i] = n;
    }
    for (size_t i = 0; i < NB_BLOCS; i++)
    {
        free(blocs[i]);
    }
    return NULL;
}

int main(void)
{
    pthread_t threads[NB_THREADS];
    int erreurs = 0;

    for (size_t i = 0; i < NB_THREADS; i++)
    {
        if (pthread_create(&threads[i], NULL, travailler, (void *) i) != 0)
        {
            return 2;
        }
    }
    for (size_t i = 0; i < NB_THREADS; i++)
    {
        void *message = NULL;
        pthread_join(threads[i], &message);
        if (message != NULL)
        {
            fprintf(stderr, "thread %zu : %s\n", i, (char *) message);
            erreurs++;
        }
    }
    puts(erreurs == 0 ? "ok" : "erreur");
    return erreurs != 0;
}
