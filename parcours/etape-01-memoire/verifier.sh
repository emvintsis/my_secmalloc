#!/bin/bash
# Vérifie l'étape 1, sur une copie de tes fichiers.
ici=$(cd "$(dirname "$0")" && pwd)
tmp=$(mktemp -d) || exit 1
trap 'rm -rf "$tmp"' EXIT
cp -r "$ici/." "$tmp" && cd "$tmp" || exit 1
rm -f src/*.o test/*.o test/test
echecs=0

resultat() {
    if [ "$2" -eq 0 ]; then
        echo "[OK]    $1"
    else
        echo "[ECHEC] $1"
        echecs=$((echecs + 1))
    fi
}

cat > controle.c <<'EOF'
#define _GNU_SOURCE
#include <stdio.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>
#include "predictions.h"

/* Vrai si écrire à l'indice i plante, après un mmap de n octets suivi de vide. */
static int plante(size_t n, size_t i)
{
    pid_t pid = fork();
    if (pid == 0)
    {
        unsigned char *z = mmap(NULL, 1 << 20, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        z = mmap(z, n, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
        *(volatile unsigned char *) (z + i) = 1;
        _exit(0);
    }
    int etat = 0;
    waitpid(pid, &etat, 0);
    return WIFSIGNALED(etat);
}

static int premier(size_t n, size_t i)
{
    return i > 0 && i < (1 << 20) && plante(n, i) && !plante(n, i - 1);
}

int main(void)
{
    printf("%d sizeof(struct s1)\n", SIZEOF_S1 != sizeof(struct s1));
    printf("%d sizeof(struct s2)\n", SIZEOF_S2 != sizeof(struct s2));
    printf("%d sizeof(struct s3)\n", SIZEOF_S3 != sizeof(struct s3));
    printf("%d sizeof(struct s4)\n", SIZEOF_S4 != sizeof(struct s4));
    printf("%d premier plantage après un mmap de 100\n", !premier(100, PLANTE_APRES_100));
    printf("%d premier plantage après un mmap de 4096\n", !premier(4096, PLANTE_APRES_4096));
    printf("%d premier plantage après un mmap de 4097\n", !premier(4097, PLANTE_APRES_4097));
    return 0;
}
EOF
echo "Exercice 1 : prédictions"
if gcc -I. controle.c -o controle 2>erreurs; then
    while read -r code nom; do resultat "$nom" "$code"; done < <(./controle)
else
    resultat "predictions.h compile" 1
    head -5 erreurs
fi

echo "Exercice 2 : arène"
timeout 60 make test >sortie 2>&1 && [ -x test/test ]
code=$?
resultat "make test compile et tous les tests passent" $code
[ $code -eq 0 ] || tail -12 sortie
[ -f test/test ] && make clean >/dev/null 2>&1 && [ -z "$(find . -name '*.o')" ] && [ ! -f test/test ]
resultat "make clean supprime les fichiers générés" $?

echo
[ "$echecs" -eq 0 ] && echo "Étape 1 réussie." && exit 0
echo "Il reste $echecs point(s) à corriger."
exit 1
