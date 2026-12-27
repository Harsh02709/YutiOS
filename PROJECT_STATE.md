# Yuti OS 0.1 • development on finals

The x86-64 modular monolithic kernel boots an interactive desktop via Limine
on the offline QEMU PC. Seven native apps share the event loop, guarded
graphics buffers, IRQ-driven input, RTC, RAM files and local search index.

At aeb86e3, RAM is still the default. Linux and WSL2 users can opt into
a dedicated 2 MiB virtual disk. Storage in Files and Settings or the
Terminal snapshot command saves Home. The guest restores the latest usable
copy at boot. See docs/STORAGE.md, docs/BUILD.md and docs/CLOUD.md.

The next integration is firmware-aware shutdown. The current UEFI boot
test reaches the desktop but shutdown can hang under OVMF. No user-mode
isolation, networking, permanent installation or physical hardware support.
See TEST_RESULTS.md and checkpoints/LATEST.md for evidence.
