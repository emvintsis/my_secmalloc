/* Exercice 3 : ce programme plante. Trouve pourquoi avec gdb,
 * puis corrige-le. Il doit afficher "pointeur inconnu". */
#include <stddef.h>
#include <stdio.h>

#define NB_BLOCS 4

typedef struct
{
    void *ptr;
    size_t size;
    int busy;
} desc_t;

static char g_data[64];
static desc_t g_meta[NB_BLOCS];
static size_t g_count = 0;

static void ajouter(void *ptr, size_t size)
{
    g_meta[g_count].ptr = ptr;
    g_meta[g_count].size = size;
    g_meta[g_count].busy = 1;
    g_count++;
}

/* Renvoie le descripteur de ptr, ou NULL si ptr est inconnu. */
static desc_t *chercher(const void *ptr)
{
    size_t i = 0;
    
    while (i < g_count)
    {
        if (g_meta[i].ptr != ptr)
            i++;
        else return &g_meta[i];
    }
    return NULL;
}

int main(void)
{
    int inconnu = 0;

    ajouter(&g_data[0], 32);
    ajouter(&g_data[32], 32);

    if (chercher(&inconnu) == NULL)
    {
        puts("pointeur inconnu");
    }
    return 0;
}
