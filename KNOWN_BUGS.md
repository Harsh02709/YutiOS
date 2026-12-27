# Issues

## PWR-01 • OVMF shutdown hangs • medium

Boot with OVMF and run shutdown in Terminal. The guest logs the shutdown
request but halts without closing QEMU. The port in arch/x86_64/platform.c
assumes SeaBIOS. The OVMF guest has a different PIIX4 PMBASE. Resolve
the control port at runtime and assert QEMU process exit in test-uefi.
