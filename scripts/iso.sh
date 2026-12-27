#!/bin/sh
set -eu
stage=$(dirname "$2")/iso-root
loader=.deps/limine
mkdir -p "$stage/boot/limine" "$stage/EFI/BOOT"
cp "$1" "$stage/boot/yuti.elf"
cp boot/limine.conf "$loader"/limine-bios.sys "$loader"/limine-bios-cd.bin \
    "$loader"/limine-uefi-cd.bin "$loader"/LICENSE "$stage/boot/limine/"
cp assets/DejaVu-LICENSE.txt "$stage/"
cp "$loader"/BOOTX64.EFI "$stage/EFI/BOOT/"
xorriso -as mkisofs -quiet -V YUTI -b boot/limine/limine-bios-cd.bin \
    -no-emul-boot -boot-load-size 4 -boot-info-table --efi-boot boot/limine/limine-uefi-cd.bin \
    -efi-boot-part --efi-boot-image --protective-msdos-label "$stage" -o "$2"
"$loader"/limine bios-install "$2"
