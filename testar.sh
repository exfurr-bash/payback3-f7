#!/bin/sh
set -eu
raiz=$(cd -- "$(dirname -- "$0")" && pwd)
tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT
gcc -std=gnu11 -Wall -Wextra -Werror -pthread "$raiz/Menu/testes/memstream.c" -o "$tmp/memstream"
"$tmp/memstream"
python3 -B "$raiz/Menu/testes/backup.py"
python3 -B "$raiz/Menu/testes/iniciar.py"
if [ "$#" -gt 0 ]; then
    sh "$raiz/Menu/compilar.sh"
    python3 -B "$raiz/Menu/testes/verificar.py" "$@"
fi
