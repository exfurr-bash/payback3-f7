#!/bin/sh
set -eu
source_dir=$(cd -- "$(dirname -- "$0")" && pwd)
output_dir=${1:-"$source_dir"}
output_dir=$(cd -- "$output_dir" && pwd)
cd -- "$source_dir"
compile_menu() {
    clang -target x86_64-pc-windows-msvc -Oz -ffreestanding -fno-builtin -fno-math-errno \
        -fno-jump-tables -fno-stack-protector -funwind-tables -Wall -Wextra \
        -Werror -c menu.c "$@"
}
compile_menu -o "$output_dir/menu.obj"
compile_menu -DBETA -o "$output_dir/menu-beta.obj"
compile_menu -DBETA_13 -o "$output_dir/menu-1.3.obj"
