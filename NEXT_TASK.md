# Next integration

Reproduce 6c2641e or newer with make setup, make test, make test-uefi,
make test-exceptions and make test-integration. Keep the offline RAM default.

Add a disposable 2 MiB QEMU IDE image with model, serial and capacity checks.
Implement explicit Home snapshots with integrity checks and safe recovery.
Inspect filesystem/ramfs.c, desktop/windows.c, apps/terminal and scripts/qemu.sh.
Use only dedicated VM test files. Test a blank image, wrong device, interrupted
write, corrupted data, save and search after reboot, plus the desktop workflow.
