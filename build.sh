#!/usr/bin/env bash
# Builds every program into build/, or only the folders given as arguments.
# Usage: bash build.sh [folder...]
set -euo pipefail
cd "$(dirname "$0")"

CC=${CC:-gcc}
CFLAGS=${CFLAGS:--std=gnu17 -O2 -Wall -Wextra}

build_c() {
    $CC $CFLAGS -o "$2/$(basename "$1" .c)" "$1"
}

# A .l file may have a .y file with the same name next to it.
build_lex() {
    local base=${1%.l} out=$2
    local name=${base##*/}
    local sources=("$out/$name.yy.c")
    flex -o "$out/$name.yy.c" "$1"
    if [ -e "$base.y" ]; then
        bison -d -o "$out/$name.tab.c" "$base.y"
        sources+=("$out/$name.tab.c")
    fi
    $CC $CFLAGS -I"$out" -o "$out/$name" "${sources[@]}"
}

build_folder() {
    local folder=${1%/}
    local out=build/$folder source
    echo "Building $folder"
    mkdir -p "$out"
    for source in "$folder"/*; do
        case $source in
            *.c) build_c "$source" "$out" ;;
            *.l) build_lex "$source" "$out" ;;
            *.txt) cp "$source" "$out/" ;;
        esac
    done
}

if [ $# -eq 0 ]; then
    set -- cycle-*/*/
fi
for folder in "$@"; do
    build_folder "$folder"
done
