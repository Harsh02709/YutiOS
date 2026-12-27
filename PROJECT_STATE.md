# Yuti OS 0.1 • development on finals

The original x86-64 modular monolithic kernel boots via Limine on an
offline QEMU PC. Eight native apps share the desktop event loop, guarded
graphics buffers, IRQ-driven input, RTC, RAM files and offline index.
System includes a Task Manager view for open and minimized windows.
Alt+Left and Alt+Right snap windows. The compositor skips hidden clients.
Alt+8 opens Paint. Saved drawings reopen from Files and Search. Files
supports name and size sorting, plus Ctrl+I for properties.

The default is RAM only. Linux and WSL2 hosts can attach a dedicated
2 MiB virtual disk with `make run-home`. A snapshot saves the contents of
Home, excluding unsaved editor changes. See [Storage](docs/STORAGE.md).
Search supports prefixes, quoted text and Home or Guides filters.
Notes, Calculator, Terminal and Search share a guest text clipboard.

The clock panel now includes Gregorian date navigation, dated Notes,
stopwatch splits and a countdown. See [the checkpoint](checkpoints/LATEST.md)
and [test evidence](TEST_RESULTS.md). Prerequisites are in [Build](docs/BUILD.md)
and [Cloud](docs/CLOUD.md). Clock runs on a cooperative worker with a guarded stack.
All applications still run on the same kernel thread. User-mode isolation,
networking, permanent installation and physical hardware remain future work.

Session 07 reached 05f37d8. The guest passes a trusted ring 3 boot
probe. The eight windowed apps remain kernel code. Calculator supports
scientific functions with angle-aware history. Paint includes a viewer.
Clock uses timed waits and explicit notifications. See NEXT_TASK.md.
