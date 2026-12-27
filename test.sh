#!/bin/sh
set -eu
root=$(cd -- "$(dirname -- "$0")" && pwd)
tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT
gcc -std=gnu11 -Wall -Wextra -Werror "$root/Menu/tests/gamepad.c" -o "$tmp/gamepad" -lm
"$tmp/gamepad"
gcc -std=gnu11 -Wall -Wextra -Werror -pthread "$root/Menu/tests/memstream.c" -o "$tmp/memstream"
"$tmp/memstream"
gcc -std=gnu11 -Wall -Wextra -Werror "$root/Menu/tests/photo_png.c" -o "$tmp/photo"
"$tmp/photo" "$tmp/rgba.png" "$tmp/bgra.png"
python3 -B "$root/Menu/tests/test_photo.py" "$tmp/rgba.png" "$tmp/bgra.png"
python3 -B "$root/Menu/tests/test_backup.py"
python3 -B "$root/Menu/tests/test_launchers.py"
if [ "$#" -gt 0 ]; then
    sh "$root/Menu/compile.sh"
    python3 -B "$root/Menu/tests/verify.py" "$@"
fi
