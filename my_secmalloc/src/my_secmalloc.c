#define _GNU_SOURCE
#include "my_secmalloc.private.h"
#include <stdio.h>
#include <alloca.h>
#include <unistd.h>
#include <sys/mman.h>
#include <string.h>

static unsigned char *g_data = NULL; /* l'étagère */
static my_desc_t *g_meta = NULL;     /* le carnet */
static size_t g_nb = 0;              /* nombre de lignes utilisées */
void my_afficher_blocs(void)
{
    for (size_t i = 0; i < g_nb; i++)
    {
        printf("bloc %zu : position %zu, capacite %zu, demandee %zu, %s\n",
               i, (size_t)(g_meta[i].ptr - g_data),
               g_meta[i].capacite, g_meta[i].demandee,
               g_meta[i].etat == MY_LIBRE ? "libre" : "occupe");
    }
}

size_t my_arrondir_16(size_t n)
{
    if (n > SIZE_MAX - 15)
        return 0; // un size t revient a 0 une fois la limite depassee, je traite cette possibilite avant
    if (n % 16 == 0 || n == 0)
        return n;
    while (n % 16 != 0)
        n++;
    return n;
}

bool my_init(void)
{
    if (g_data != NULL || g_meta != NULL) // je verifie que c'est le premier appel de init 
        return true;
    void *zone_data = mmap(NULL, MY_TAILLE_DATA, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0); // je cree une zone pour les data 
    if (zone_data == MAP_FAILED)
        return false;
    void *zone_meta = mmap(NULL, MY_TAILLE_META, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0); // je cree une zone pour les meta 
    if (zone_meta == MAP_FAILED) {
        munmap(zone_data, MY_TAILLE_DATA); // si ca echoue je unmap data 
        return false;
    }
    g_data = zone_data;
    g_meta = zone_meta;
    g_meta[0].ptr = zone_data; // je cree la premiere ligne du tableau
    g_meta[0].capacite = MY_TAILLE_DATA;
    g_meta[0].etat = MY_LIBRE;
    g_nb = 1;
    return true;
}

size_t my_chercher_libre(size_t capacite) {
    for (size_t i = 0; i < g_nb; i++) {
        if (capacite <= g_meta[i].capacite) return i;
    }
    return MY_AUCUN;
}

void *my_malloc(size_t size)
{
    (void)size;
    return NULL;
}
void my_free(void *ptr)
{
    (void)ptr;
}
void *my_calloc(size_t nmemb, size_t size)
{
    (void)nmemb;
    (void)size;
    return NULL;
}

void *my_realloc(void *ptr, size_t size)
{
    (void)ptr;
    (void)size;
    return NULL;
}

#ifdef DYNAMIC
void *malloc(size_t size)
{
    return my_malloc(size);
}
void free(void *ptr)
{
    my_free(ptr);
}
void *calloc(size_t nmemb, size_t size)
{
    return my_calloc(nmemb, size);
}

void *realloc(void *ptr, size_t size)
{
    return my_realloc(ptr, size);
}

#endif
