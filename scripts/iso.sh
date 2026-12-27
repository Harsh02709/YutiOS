#!/bin/sh
set -eu
# Keep alternate displays independent, even under parallel Make.
stage=$(dirname "$2")/iso-root${3:+-$3}
loader=.deps/limine
mkdir -p "$stage/boot/limine" "$stage/EFI/BOOT"
cp "$1" "$stage/boot/yuti.elf"
if test -n "${3:-}"; then
    sed "s/resolution:.*/resolution: ${3}x32/" boot/limine.conf > "$stage/boot/limine/limine.conf"
else
    cp boot/limine.conf "$stage/boot/limine/"
fi
cp "$loader"/limine-bios.sys "$loader"/limine-bios-cd.bin \
    "$loader"/limine-uefi-cd.bin "$loader"/LICENSE "$stage/boot/limine/"
cp assets/DejaVu-LICENSE.txt "$stage/"
cp "$loader"/BOOTX64.EFI "$stage/EFI/BOOT/"
xorriso -as mkisofs -quiet -V YUTI -b boot/limine/limine-bios-cd.bin \
    -no-emul-boot -boot-load-size 4 -boot-info-table --efi-boot boot/limine/limine-uefi-cd.bin \
    -efi-boot-part --efi-boot-image --protective-msdos-label "$stage" -o "$2"
"$loader"/limine bios-install "$2"
