# Yuti OS v0.1

The desktop, visual refinements and local QEMU kit were tested together
at [a901f63](https://github.com/Harsh02709/YutiOS/commit/a901f635911d37ae7e65731f69aa9ef3b368e88e).
See the [verification record](TEST_RESULTS.md#v01-combined-check) and
[kit instructions](../QUICKSTART.txt).

The original x86-64 modular monolithic kernel boots via Limine on an
offline QEMU PC. Eight native apps share the desktop event loop, guarded
graphics buffers, IRQ-driven input, RTC, RAM files and offline index.
System includes a Task Manager view for open and minimized windows.
Alt+Left and Alt+Right snap windows. The compositor skips hidden clients.
Alt+8 opens Paint. Saved drawings reopen from Files and Search. Files
supports name and size sorting, plus Ctrl+I for properties.

The default is RAM only. Linux and WSL2 hosts can attach a dedicated
2 MiB virtual disk with `make run-home`. A snapshot saves the contents of
Home, excluding unsaved editor changes. See [Storage](../STORAGE.md).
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
Settings supports keyboard navigation, three finishes for the lake
drawing and explicit Home presets. Terminal distinguishes commands
from output and scrolls long input. Search marks the selected result
and keeps the preview action aligned with it.

Five build-time ELF64 images run at ring 3. The desktop waits for each
launch. `run duet` preempts two private tasks on timer interrupts.
`wc path` reads one snapshot. `letters path` runs a producer and consumer
through a blocking kernel pipe. Notes uses these calls for Stats on a
selection or the whole document. There is no general process launcher,
third-party installation, kernel preemption, networking or hardware target.

See [the checkpoint](../../checkpoints/LATEST.md), [Build](../BUILD.md),
[Cloud](../CLOUD.md) and [Next task](NEXT_TASK.md). GitHub Actions
checks both modes and the local QEMU kit on code pushes to `main` and `finals`.

All 26 steps of the [desktop workflow](../ACCEPTANCE.md) passed. Both verification
jobs for a901f63 passed on [GitHub Actions](https://github.com/Harsh02709/YutiOS/actions/runs/52255642265).
The release job also rebuilt the committed source twice and checked
the ISO, source archive, revision and quick start. The kit is unsigned.
The supported target is QEMU. See [known limits](../../KNOWN_BUGS.md).
