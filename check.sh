#!/bin/sh
set -eu
clang=$1
linker=$2
readelf=$3
target=$4
nasm=$5
ndisasm=$6
shift 6

for tool in make gcc "$clang" "$linker" "$readelf" "$@" git xorriso curl bsdtar sha256sum; do
    version=$("$tool" --version)
    printf '%s\n' "$version" | sed -n '1p'
done
"$nasm" -v
"$ndisasm" -v
mtools -V
pacman -Q dosfstools mingw-w64-ucrt-x86_64-qemu

temporary=$(mktemp -d)
trap 'rm -f -- "$temporary/target.o" "$temporary/target.elf"; rmdir "$temporary"' EXIT
trap 'exit 1' HUP INT TERM
printf 'int toolchain_probe;\n' |
    "$clang" --target="$target" -ffreestanding -fno-pic -fno-pie -x c -c -o "$temporary/target.o" -
"$linker" -m elf_x86_64 --no-dynamic-linker -e 0 -o "$temporary/target.elf" "$temporary/target.o"
header=$(LC_ALL=C "$readelf" -h "$temporary/target.elf")
printf '%s\n' "$header" | grep -E 'Class:.*ELF64'
printf '%s\n' "$header" | grep -E 'Machine:.*X86-64'
headers=$(LC_ALL=C "$readelf" -l -d "$temporary/target.elf")
if printf '%s\n' "$headers" | grep -Eq 'INTERP|NEEDED'; then
    printf '%s\n' 'Unexpected host runtime dependency.' >&2
    exit 1
fi
