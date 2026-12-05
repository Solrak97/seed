#!/bin/sh
set -eu

archive=$1
checksum=$2
config=$3
output=$4
kernel=${5:-}

printf '%s  %s\n' "$checksum" "$archive" | sha256sum -c -
scratch=$(mktemp -d "${output}.XXXXXX")
trap 'rm -rf -- "$scratch"' EXIT
trap 'exit 1' HUP INT TERM

bsdtar -xf "$archive" -C "$scratch"
limine=$scratch/limine-binary
root=$scratch/root
mkdir -p "$root/boot/limine" "$root/EFI/BOOT"
cp "$config" "$root/boot/limine/limine.conf"
cp "$limine/limine-bios.sys" "$limine/limine-bios-cd.bin" "$limine/limine-uefi-cd.bin" "$root/boot/limine/"
cp "$limine/BOOTX64.EFI" "$root/EFI/BOOT/"
if [ -n "$kernel" ]; then
    cp "$kernel" "$root/boot/kernel.elf"
else
    printf '%s\n' 'Building a Limine preview ISO. Add kernel sources and kernel/kernel.ld to boot Seed.'
fi

xorriso -as mkisofs -R -r -J -V SEED \
    -b boot/limine/limine-bios-cd.bin -no-emul-boot -boot-load-size 4 -boot-info-table \
    -hfsplus -apm-block-size 2048 --efi-boot boot/limine/limine-uefi-cd.bin \
    -efi-boot-part --efi-boot-image --protective-msdos-label \
    -o "$scratch/seed.iso" "$root"
"$limine/limine-tool-windows-x86/limine.exe" bios-install "$scratch/seed.iso"
mv -fT -- "$scratch/seed.iso" "$output"
