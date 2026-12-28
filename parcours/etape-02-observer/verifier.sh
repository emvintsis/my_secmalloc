#!/bin/bash
# Vérifie l'étape 2, sur une copie de tes fichiers.
ici=$(cd "$(dirname "$0")" && pwd)
tmp=$(mktemp -d) || exit 1
trap 'rm -rf "$tmp"' EXIT
cp -r "$ici/." "$tmp" && cd "$tmp" || exit 1
echecs=0

controle() {
    local nom=$1
    shift
    if "$@"; then
        echo "[OK]    $nom"
    else
        echo "[ECHEC] $nom"
        echecs=$((echecs + 1))
    fi
}
trace() { grep -Eq "$1" trace; }
compile() { make clean all >sortie 2>&1 || { tail -8 sortie; return 1; }; }
cible_ok() { [ "$(LD_PRELOAD=./observateur.so timeout 10 ./cible 2>trace)" = 1 ]; }
ls_ok() {
    ls -l /usr/bin >attendu
    LD_PRELOAD=$PWD/observateur.so timeout 60 ls -l /usr/bin >obtenu 2>trace_ls &&
        cmp -s attendu obtenu && grep -q 'malloc(' trace_ls
}

touch trace
controle "observateur.so compile" compile
controle "la cible fonctionne toujours" cible_ok
controle "malloc(1234) est tracé" trace '^malloc\(1234\) = 0x'
controle "calloc(3, 411) est tracé" trace '^calloc\(3, 411\) = 0x'
controle "realloc(..., 4321) est tracé" trace '^realloc\(0x[0-9a-f]+, 4321\) = 0x'
controle "free est tracé" trace '^free\(0x[0-9a-f]+\)'
controle "ls est tracé et son affichage ne change pas" ls_ok

echo
[ "$echecs" -eq 0 ] && echo "Étape 2 réussie." && exit 0
echo "Il reste $echecs point(s) à corriger."
exit 1
