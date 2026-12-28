#!/bin/bash
# Usage : verifier-secmalloc.sh N
# Vérifie my_secmalloc jusqu'à l'étape N (3 à 10), sur une copie du projet.
# Les étapes précédentes sont rejouées, pour repérer les régressions.
etape=$1
parcours=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d) || exit 1
trap 'rm -rf "$tmp"' EXIT
cp -r "$parcours/../my_secmalloc" "$tmp/projet" || exit 1
cd "$tmp" || exit 1
unset MSM_OUPUT MSM_SURVEILLANCE
echecs=0
CFLAGS=(-g -Wall -Wextra -I"$tmp/projet/include")
SO=$tmp/projet/lib/libmy_secmalloc.so

controle() {
    local nom=$1
    shift
    : >details
    if "$@"; then
        echo "[OK]    $nom"
    else
        echo "[ECHEC] $nom"
        tail -n 12 details | sed 's/^/        /'
        echecs=$((echecs + 1))
    fi
}

dossier() { echo "$parcours"/etape-"$(printf %02d "$1")"-*; }
compiler() { gcc "${CFLAGS[@]}" "$@" projet/src/*.c -lpthread >details 2>&1; }

tests_etape() {
    gcc "${CFLAGS[@]}" projet/src/*.c "$(dossier "$1")/test_etape.c" \
        -o "test$1" -lcriterion -lpthread >details 2>&1 || return 1
    timeout 120 "./test$1" >details 2>&1
}

mes_tests() { (cd projet && timeout 120 make clean test) >details 2>&1; }

sans_malloc_libc() {
    local o
    for f in projet/src/*.c; do
        o=$(basename "$f").o
        gcc "${CFLAGS[@]}" -c "$f" -o "$o" >details 2>&1 || return 1
        if nm -u "$o" | grep -Ew 'malloc|free|calloc|realloc|dlsym|posix_memalign|aligned_alloc' >details; then
            return 1
        fi
    done
}

# --- étape 8
preparer_rapport() {
    compiler "$(dossier 8)/scenario.c" -o scenario || return 1
    MSM_OUPUT=$tmp/rapport timeout 20 ./scenario >adresses 2>details && [ -s rapport ]
}
adresse() { awk -v q="$1" '$1 == q { print $3 }' adresses; }
# $1 : clé dans adresses, $2 : mot attendu, $3 : taille attendue (ou vide)
ligne() {
    local a
    a=$(adresse "$1")
    [ -n "$a" ] || return 1
    grep -iw -- "$a" rapport 2>/dev/null | grep -iw -- "$2" | grep -qw -- "${3:-$a}"
}
mot() { grep -iq -- "$1" rapport 2>/dev/null; }
une_fuite() { [ "$(grep -ic fuite rapport 2>/dev/null)" = 1 ]; }
sans_variable() {
    mkdir -p vide && (cd vide && timeout 20 ../scenario >/dev/null 2>../erreurs)
    [ $? -eq 0 ] && [ -z "$(ls vide)" ] && [ ! -s erreurs ]
}
programme_propre() {
    compiler "$(dossier 8)/propre.c" -o propre || return 1
    MSM_OUPUT=$tmp/rapport_propre timeout 20 ./propre 2>details &&
        grep -q 4242 rapport_propre && ! grep -Eiq 'overflow|double|fuite|inconnu' rapport_propre
}
chemin_impossible() { MSM_OUPUT=/dossier/absent/rapport timeout 20 ./scenario >/dev/null 2>&1; }

# --- étape 9
bibliotheque() { (cd projet && make clean dynamic) >details 2>&1 && [ -f "$SO" ]; }
symboles() {
    [ -f "$SO" ] || return 1
    nm "$SO" | grep ' T ' | grep -v my_ | cut -f3 -d' ' | sort >details
    [ "$(tr '\n' ' ' <details)" = "calloc free malloc realloc " ]
}
pareil() {
    [ -f "$SO" ] || return 1
    "$@" >attendu 2>/dev/null
    LD_PRELOAD=$SO timeout 60 "$@" >obtenu 2>details && cmp -s attendu obtenu
}
threads() {
    [ -f "$SO" ] || return 1
    gcc -g -O0 "$(dossier 9)/threads.c" -o threads -lpthread 2>details || return 1
    for _ in 1 2 3; do
        [ "$(LD_PRELOAD=$SO timeout 60 ./threads 2>details)" = ok ] || return 1
    done
}
rapport_dynamique() {
    [ -f "$SO" ] || return 1
    LD_PRELOAD=$SO MSM_OUPUT=$tmp/rapport_ls timeout 60 ls / >/dev/null 2>details &&
        grep -iq malloc rapport_ls
}

# --- étape 10
canari_aleatoire() {
    compiler "$(dossier 10)/canari.c" -o canari || return 1
    local a b
    a=$(./canari) && b=$(./canari) && [ -n "$a" ] && [ "$a" != "$b" ]
}
# $1 : surveillance active ou non, $2 : argument (débordement) ou rien
surveiller() {
    [ -f "$SO" ] || return 1
    gcc -g -O0 -fno-builtin "$(dossier 10)/surveillance.c" -o surveillance 2>details || return 1
    rm -f rapport_s
    LD_PRELOAD=$SO MSM_SURVEILLANCE=1 MSM_OUPUT=$tmp/rapport_s \
        timeout 20 ./surveillance "$@" 2>details && [ -s rapport_s ]
}
overflow_vivant() { surveiller deborde && [ "$(grep -ic overflow rapport_s)" = 1 ]; }
pas_de_fausse_alerte() { surveiller && ! grep -iq overflow rapport_s; }

controle "le code n'appelle pas l'allocateur de la libc" sans_malloc_libc
controle "tes propres tests passent (make clean test)" mes_tests
for ((n = 3; n <= etape && n <= 7; n++)); do
    controle "tests de l'étape $n" tests_etape "$n"
done
if [ "$etape" -ge 8 ]; then
    echo "Étape 8 : rapport"
    controle "MSM_OUPUT crée un rapport" preparer_rapport
    touch adresses
    controle "malloc : fonction, taille et adresse" ligne malloc malloc 1234
    controle "calloc : fonction et adresse" ligne calloc calloc
    controle "realloc : fonction, taille et adresse" ligne realloc realloc 3210
    controle "l'overflow est signalé avec son adresse" ligne overflow overflow
    controle "le double free est signalé" mot 'double.free'
    controle "la fuite est signalée avec sa taille" ligne fuite fuite 5555
    controle "une seule fuite est signalée" une_fuite
    controle "un programme correct ne provoque aucune alerte" programme_propre
    controle "sans MSM_OUPUT, aucun fichier ni message" sans_variable
    controle "un chemin impossible ne fait pas planter" chemin_impossible
fi
if [ "$etape" -ge 9 ]; then
    echo "Étape 9 : vrais programmes"
    controle "make clean dynamic crée lib/libmy_secmalloc.so" bibliotheque
    controle "exactement 4 symboles publics hors my_" symboles
    controle "ls -ln fonctionne" pareil ls -ln /usr/bin
    controle "sort fonctionne" pareil sort /etc/services /etc/passwd
    controle "bash et ses sous-processus fonctionnent" pareil bash -c 'for i in 1 2 3; do echo "$(ls / | wc -l) $i"; done'
    controle "8 threads en parallèle, 3 fois de suite" threads
    controle "le rapport fonctionne avec LD_PRELOAD" rapport_dynamique
fi
if [ "$etape" -ge 10 ]; then
    echo "Étape 10 : bonus"
    controle "le canari change à chaque exécution" canari_aleatoire
    controle "la surveillance signale un overflow, une seule fois" overflow_vivant
    controle "la surveillance ne crée pas de fausse alerte" pas_de_fausse_alerte
fi

echo
[ "$echecs" -eq 0 ] && echo "Étape $etape réussie." && exit 0
echo "Il reste $echecs point(s) à corriger."
exit 1
