#!/bin/bash
# Vérifie l'étape 0. Travaille sur une copie : tes fichiers ne changent pas.
ici=$(cd "$(dirname "$0")" && pwd)
tmp=$(mktemp -d) || exit 1
trap 'rm -rf "$tmp"' EXIT
cp -r "$ici/." "$tmp" && cd "$tmp" || exit 1
rm -f src/*.o test/*.o test/test ./*.a
echecs=0

controle() {
    local nom=$1
    shift
    if "$@" >/dev/null 2>&1; then
        echo "[OK]    $nom"
    else
        echo "[ECHEC] $nom"
        echecs=$((echecs + 1))
    fi
}

lib_creee()    { make static && [ -f liboutils.a ]; }
debogage()     { readelf -S src/outils.o | grep -q debug_info; }
a_jour()       { [ -f liboutils.a ] && make -q liboutils.a; }
entete_suivi() { a_jour && sleep 1 && touch include/outils.h && ! make -q liboutils.a; }
tests_ok()     { make test && [ -x test/test ]; }
nettoyage()    { [ -f src/outils.o ] && make clean && [ -z "$(ls src/*.o test/*.o test/test ./*.a 2>/dev/null)" ]; }
cibles_phony() {
    touch static test/ clean
    local r=0
    make -n clean | grep -q rm || r=1
    rm -f static clean
    return $r
}

# Remplace est_aligne16 par une version fausse : tes tests doivent échouer.
# La version juste doit passer, pour écarter un simple échec de compilation.
lancer_avec() {
    cat > faux.c <<EOF
#include <stdint.h>
#include "outils.h"
size_t align16(size_t n) { return (n + 15) / 16 * 16; }
bool est_aligne16(const void *ptr) { uintptr_t a = (uintptr_t) ptr; (void) a; return $1; }
EOF
    gcc -I./include faux.c test/test.c -o faux -lcriterion && ./faux
}
detecte() { lancer_avec 'a % 16 == 0' && ! lancer_avec "$1"; }

gdb_corrige() {
    gcc -Wall -Wextra -Werror gdb/chercheur.c -o chercheur &&
        [ "$(./chercheur)" = "pointeur inconnu" ]
}

echo "Exercice 1 : Makefile"
controle "make static crée liboutils.a" lib_creee
controle "les symboles de débogage sont présents" debogage
controle "rien n'est recompilé sans changement" a_jour
controle "modifier outils.h force la recompilation" entete_suivi
controle "make clean marche même si un fichier 'clean' existe" cibles_phony
echo "Exercice 2 : Criterion"
controle "make test compile et tous les tests passent" tests_ok
controle "make clean supprime les fichiers générés" nettoyage
controle "tes tests refusent un est_aligne16 toujours vrai" detecte true
controle "tes tests refusent un est_aligne16 toujours faux" detecte false
controle "tes tests refusent un alignement sur 8" detecte 'a % 8 == 0'
echo "Exercice 3 : gdb"
controle "chercheur affiche 'pointeur inconnu' sans planter" gdb_corrige

echo
if [ "$echecs" -eq 0 ]; then
    echo "Étape 0 réussie."
else
    echo "Il reste $echecs point(s) à corriger."
    exit 1
fi
