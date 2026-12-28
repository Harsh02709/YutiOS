# v0.1 documentation and source tour

- Added the [study guide](docs/Yuti-OS-Study-Guide.pdf), a 28-second
  [QEMU recording](docs/Yuti-OS-Tour.mp4) and a [reading index](docs/README.md).
- Annotated the boot path, desktop, application logic, drivers, tests
  and build tools. The [project records](docs/records/PROJECT_STATE.md)
  now live together under `docs/records/`.

# 0.1 • local QEMU kit

- Established the permanent finals branch, master requirements and recovery protocol.
- Added the first bootable kernel, low-level drivers, memory services, runtime,
  host-side application engines and offline QEMU tests.
- Rendered the boot emblem, sketched eclipse wallpaper and native window
  manager. Integrated seven apps and QMP workflow tests through shutdown.
- Added guarded, non-executable kernel data pages and exercised hardware faults in QEMU.
- Added an optional QEMU Home disk, explicit snapshots in Settings and
  Terminal, recovery checks and an offline search test across reboots.
- Fixed the OVMF shutdown hang by reading the PIIX4 power base.
- Added a guest-only clipboard, Calculator result copying and safe
  single-line paste in Terminal and Search.
- Added quoted phrase matching, Home and Guides filters, a Task Manager
  view in System and a combined verification target.
- Added a live clock and calendar with daily Home notes, stopwatch splits,
  a countdown and tests for minimum through Full HD desktop sizes.
- Scheduled Clock on its own guarded kernel stack. Added live read-only
  worker statistics in System and a host context-switch regression test.
- Added keyboard and edge snapping with previews. Paint saves 80×48
  drawings in Home and opens them from Files and Search.
- Culled covered windows, interiors of shadows and hidden wallpaper.
  Limited quiet refreshes and corrected a clipped glyph overhang.
- Added Files sorting and properties, Paint rectangles and color picking.
  Rechecked overwrites after external edits and guarded repeated input.
- Added worker notifications and timed waits. Clock waits until the
  next sample or timer deadline and wakes early for control changes.
- Added scientific math, degree/radian history and keyboard controls.
- Added image viewing, zoom and folder navigation inside Paint.
- Entered ring 3 with private page tables and verified the interrupt
  gate, protection faults and allocator recovery on each boot.
- Linked a bundled ELF64 program for Terminal with bounded character
  output, a PIT deadline, fault recovery and frame accounting.
- Added a real splash test, deterministic ISO metadata, dual-mode
  verification on finals and a repeatable local QEMU kit.
- Extended the ELF tests to the embedded bytes and the OVMF session.
- Added a visual one-time alarm that follows the guest RTC across midnight.
- Added bulk replacement in Notes and optional dock hover motion.
- Filtered Search by validated contents. Synchronized mouse tests after
  reboot, fixed opening renamed drawings and checked every saved pixel.
- Added selectable bitwise widths, copyable base conversions and width
  recall to Calculator. Added in-place previews to Search and shared
  the existing Paint scaling code with the preview.
- Restricted key repeats to the original focus during window changes.
- Embedded a second one-page ELF for `wc path`. Added indexed reads
  from one bounded input, launch cleanup and both firmware tests.
- Added filtered one-edit spelling suggestions, a revision check for
  cached hits and the `index` command for memory and bucket counts.
- Added a visual Alt+Tab switcher for open and minimized windows.
- Added Activity, explicit saved desktop presets and folder-scoped search.
- Preempted two ring 3 tasks on the PIT. Added a blocking pipe between
  separately linked programs for the letters command and Notes statistics.
- Added keyboard navigation and focus feedback in Settings. Recovered
  lost button and Alt releases after input queue overflow.
- Verified blocked senders after early reader exit in a separate boot
  image. Added the unexpected QEMU monitor reply to startup errors.
- Added three finishes for the lake sketch, keyboard and mouse selection
  and v1-compatible preference loading. Distinguished the restore button
  from maximize and aligned the power controls with launcher icons.
- Kept Terminal input visible when editing and scrolling long lines.
  Separated command, result and error colors from ordinary output.
  Fixed the Search caret covering text, showed selected results and
  clarified shortcuts for empty results and spelling suggestions.
- Added a checksum-covered quick start and a reproducible recording
  procedure. The optional `make record` drives an offline guest with
  QMP and captures the actual screen using FFmpeg.
- Reused the firmware startup allowance for the clipboard reset and
  initial GDB batches. The Home test now waits for the wallpaper picker
  to close before checking the applied finish.
- Verified the combined v0.1 desktop and the local kit at a901f63.
  Booted the extracted ISO and followed the quick start to shutdown.
  See [the test record](docs/records/TEST_RESULTS.md#v01-combined-check).
