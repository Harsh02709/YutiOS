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

The eight graphical apps remain kernel code. System shows display
transfers and input IRQs in Activity. Alt+Tab supports reverse traversal
and minimized windows. Ctrl+F in Files scopes Search to a folder.
Settings supports keyboard navigation and explicit Home presets.

Five build-time ELF64 images run at ring 3. The desktop waits for each
launch. `run duet` preempts two private tasks on timer interrupts.
`wc path` reads one snapshot. `letters path` runs a producer and consumer
through a blocking kernel pipe. Notes uses these calls for Stats on a
selection or the whole document. There is no general process launcher,
third-party installation, kernel preemption, networking or hardware target.

See [the checkpoint](checkpoints/LATEST.md), [Build](docs/BUILD.md),
[Cloud](docs/CLOUD.md) and [Next task](NEXT_TASK.md). GitHub Actions
checks both modes and the local QEMU kit on code pushes to finals.

The §43 desktop milestone has passed all 26 steps. The optional Home
snapshot also survived a guest reboot. This count covers the workflow
only. See FEATURE_MATRIX.md for individual capabilities and KNOWN_BUGS.md
for limitations. Both CI modes passed at 15d1791. The 93fa42c local kit
contains the same release ISO and adds a separate early-close test to
the source. See TEST_RESULTS.md for a local QMP startup failure and reruns.
