# Yuti OS 0.1 • development on finals

The original x86-64 modular monolithic kernel boots via Limine on an
offline QEMU PC. Seven native apps share the desktop event loop, guarded
graphics buffers, IRQ-driven input, RTC, RAM files and offline index.
System includes a Task Manager view for open and minimized windows.

The default is RAM only. Linux and WSL2 hosts can attach a dedicated
2 MiB virtual disk with `make run-home`. A snapshot saves the contents of
Home, excluding unsaved editor changes. See [Storage](docs/STORAGE.md).
Search supports prefixes, quoted text and Home or Guides filters.
Notes, Calculator, Terminal and Search share a guest text clipboard.

The latest implementation is effbc79. See [the checkpoint](checkpoints/LATEST.md)
and [test evidence](TEST_RESULTS.md). Build prerequisites are in
[Build](docs/BUILD.md) and [Cloud](docs/CLOUD.md). The next priority is a
clock and calendar. Processes, user-mode isolation, networking, permanent
installation and physical hardware support remain outside the tested scope.
