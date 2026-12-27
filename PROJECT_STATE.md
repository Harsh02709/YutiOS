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
Search supports prefixes, quoted text, locations, validated file types
and read-only previews. Single-word misses can suggest an indexed word.
Ctrl+H in Notes replaces all exact matches.
Notes, Calculator, Terminal and Search share a guest text clipboard.

Calculator supports scientific functions, angle-aware history and
selectable 8, 16 or 32-bit bitwise operations in Programmer. Paint
includes a viewer. Clock uses cooperative timed waits for its RTC sample,
calendar, dated Notes, stopwatch and countdown. A one-shot alarm
follows the guest RTC even while the clock panel is closed. See [test evidence](TEST_RESULTS.md) for coverage.

The eight graphical apps remain kernel code. Terminal launches two
separately linked ELF64 programs synchronously at ring 3. Try `run hello`
and `wc /docs/memory.txt`. The word counter gets a read-only snapshot of
one file. Only bundled images are executable. Third-party apps, general
process isolation, networking and hardware installation remain future work.

See [the checkpoint](checkpoints/LATEST.md), [Build](docs/BUILD.md),
[Cloud](docs/CLOUD.md) and [Next task](NEXT_TASK.md). GitHub Actions
runs both verification modes and a local release kit check. No binaries
are published by the workflow.

Both verification modes and the local kit passed at 98b43ba. Recent
work adds spelling suggestions and a visual Alt+Tab switcher. See
[current results](TEST_RESULTS.md) for the latest checks.
