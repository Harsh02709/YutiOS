# Next integration

Fix the QEMU PC shutdown hang under OVMF. In arch/x86_64/platform.c,
replace the fixed PM1 control port with the enabled PIIX4 PMBASE plus
the PM1 control offset. Restrict commands to the expected device. In a
QMP test, boot the normal image, run shutdown from Terminal and check
the process exit code and serial markers. Exercise SeaBIOS and OVMF.

Run make setup, make test, make test-uefi, make test-integration,
make test-exceptions and make test-storage. Preserve RAM as the default.
Once both firmware modes shut down cleanly, continue priority E with a
bounded guest text clipboard and offline search phrases and filters.
