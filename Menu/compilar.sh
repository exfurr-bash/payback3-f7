#!/bin/sh
set -eu
diretorio=$(cd -- "$(dirname -- "$0")" && pwd)
saida=${1:-"$diretorio"}
saida=$(cd -- "$saida" && pwd)
cd -- "$diretorio"
compilar_menu() {
    clang -target x86_64-pc-windows-msvc -Oz -ffreestanding -fno-builtin -fno-math-errno \
        -fno-jump-tables -fno-stack-protector -funwind-tables -Wall -Wextra \
        -Werror -c menu.c "$@"
}
compilar_menu -o "$saida/menu.obj"
compilar_menu -DBETA -o "$saida/menu-beta.obj"
