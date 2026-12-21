#!/bin/sh
set -eu
root=$(cd -- "$(dirname -- "$0")" && pwd)
tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT
gcc -std=gnu11 -Wall -Wextra -Werror -pthread "$root/Menu/tests/memstream.c" -o "$tmp/memstream"
"$tmp/memstream"
python3 -B "$root/Menu/tests/test_backup.py"
python3 -B "$root/Menu/tests/test_launchers.py"
if [ "$#" -gt 0 ]; then
    sh "$root/Menu/compile.sh"
    python3 -B "$root/Menu/tests/verify.py" "$@"
fi
