#!/bin/bash
# Bilan : rejoue toutes les étapes, puis compile avec des contrôles renforcés.
ici=$(cd "$(dirname "$0")" && pwd)
tmp=$(mktemp -d) || exit 1
trap 'rm -rf "$tmp"' EXIT
projet=$ici/../../my_secmalloc
code=0

"$ici/../commun/verifier-secmalloc.sh" 10 || code=1

echo
echo "Analyse statique : à lire, un avertissement n'est pas toujours un bug"
gcc -std=gnu17 -O2 -fanalyzer -Wall -Wextra -Wconversion -Wshadow -Wformat=2 \
    -I"$projet/include" -c "$projet"/src/my_secmalloc.c -o "$tmp/analyse.o" 2>"$tmp/avis"
if [ -s "$tmp/avis" ]; then
    grep -E 'warning:|error:' "$tmp/avis" | sort | uniq -c
else
    echo "Aucun avertissement."
fi

todo=$(grep -rnE 'TODO|FIXME|XXX' "$projet/src" "$projet/include")
[ -n "$todo" ] && echo && echo "Il reste des notes dans le code :" && echo "$todo"
exit $code
