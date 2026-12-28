# Feature status

The table distinguishes host checks, VM boot checks and integrated desktop
tests. See the [test record](TEST_RESULTS.md) for commands and revisions.

| Capability | Status | Evidence |
|---|---|---|
| Release baseline | VERIFIED | See [latest checkpoint](../../checkpoints/LATEST.md) |
| Build and ISO, kernel entry, COM1, frame map, heap self-test, PIC and timer | BOOT-TESTED | BIOS and UEFI |
| Renderer, splash, sketch, fonts, paired draw/display buffers | INTEGRATION-TESTED | Host guards, BIOS/UEFI, screenshots |
| Keyboard, mouse and desktop window manager | INTEGRATION-TESTED | QMP click, drag, resize, switch, minimize, restore, maximize, close |
| Files, Notes, RAM filesystem and offline search | INTEGRATION-TESTED | Created directory, saved, searched, reopened |
| Terminal, Calculator, System | INTEGRATION-TESTED | Real commands, arithmetic, live statistics |
| Settings | INTEGRATION-TESTED | Preferences displayed and a Home snapshot saved in Storage |
| Reboot and shutdown | INTEGRATION-TESTED | Second boot and QEMU process exit |
| Guarded kernel data mappings and desktop buffers | INTEGRATION-TESTED | 6c2641e, BIOS and UEFI, QEMU guard and NX faults |
| Optional IDE Home disk, snapshots, UI, search after reboot and fallback | INTEGRATION-TESTED | aeb86e3, QEMU and injected host failures, docs/STORAGE.md |
| UEFI shutdown | INTEGRATION-TESTED | 990eabe, OVMF power port and process exit |
| Guest clipboard | INTEGRATION-TESTED | db0553d, four apps, rejected multiline command, reset |
| Phrase search and location filters | INTEGRATION-TESTED | 5856221, shell, graphical filters, index changes and reload |
| Task Manager in System | INTEGRATION-TESTED | effbc79, restore, close, dirty Notes veto and cancellation |
| Clock, calendar and dated Home notes | INTEGRATION-TESTED | RTC, 12/24-hour display, leap day and Notes at 800x600 and 1280x720 |
| Stopwatch and countdown | INTEGRATION-TESTED | Host tick fixtures and QEMU background operation, split, pause and one expiry |
| Display sizes | INTEGRATION-TESTED | QEMU 800x600, 1024x768, 1280x720 and 1920x1080. 1366x768 HOST-TESTED only |
| Cooperative kernel workers, guarded stacks and clock expiry | INTEGRATION-TESTED | 058622b, worker view, tick wrap, six guest fault cases |
| Window snapping and restoration | INTEGRATION-TESTED | 3df77da and 0b28a41, edge previews, keyboard and compact bounds |
| Native Paint and Home routing | INTEGRATION-TESTED | QEMU drawing, rectangle, fill, erase, close veto, reboot, Files and Search. Color pickup host-tested |
| Files sorting and properties | INTEGRATION-TESTED | F3 and Ctrl+I on a drawing, full path in host tests, storage status before and after reboot |
| Occlusion and clipped repaint | INTEGRATION-TESTED | Host pixel comparisons and QEMU cover and reveal |
| Confirmation safety | INTEGRATION-TESTED | Repeated Enter and Delete in QEMU. Intervening writes and moves host-tested |
| Timed worker waits and flag notifications | INTEGRATION-TESTED | 8f83f2a, masked wake, timeout, rollover, Clock rearming and worker view |
| Scientific calculator, angle units and history | INTEGRATION-TESTED | eae1489 and a3c369b, keypad, terminal and numerical reference tests |
| Paint viewer, navigation, zoom and pan | INTEGRATION-TESTED | b5721b8, guest pixels and host stale file checks |
| Private page tables and ring 3 boot probe | INTEGRATION-TESTED | 05f37d8, GDB selectors, distinct CR3, five controlled faults, clean return |
| Embedded ELF, bounded int 0x80 calls and return | INTEGRATION-TESTED | c87c86e through 3d07e7f, linked payload, BIOS and OVMF launch, frame and timeout recovery |
| ISO staging, splash and local QEMU kit | INTEGRATION-TESTED | 3d07e7f, two independent release builds on one runner, guest checks and file hashes |
| RTC alarm | INTEGRATION-TESTED | 6329bef, cross-midnight guest and latched indicator |
| Notes replace all | INTEGRATION-TESTED | 1e4634c through f759b1d, count, held Enter, undo, redo, save and reopen |
| Dock motion preference | INTEGRATION-TESTED | d0028ee through f759b1d, six-pixel lift, exact restoration, motion off and click |
| Text and Paint filters | INTEGRATION-TESTED | f759b1d and 936c7d1, type, scope, reboot and matching pixels |
| Paint Open after rename | HOST-TESTED | 936c7d1, exact name, conflict and suffix fallback |
| Programmer word lengths and conversions | INTEGRATION-TESTED | b4eaaca, all byte values, width recall, clipboard and two guest sizes |
| Text and image previews | INTEGRATION-TESTED | c4f3734 and 61e3694, scrolling, compact preview, deleted path, focus and image |
| Held keys during focus transfer | INTEGRATION-TESTED | 61e3694, repeated Enter opens and cleanly closes a note |
| Two bundled ELFs, read-only input and wc | INTEGRATION-TESTED | 98b43ba, BIOS and OVMF, 0 to 4,095 bytes, teardown and subsequent launch |
| Local suggestion, index counters and revision cache | INTEGRATION-TESTED | a2bb95e, filters, typo acceptance, cache invalidation and index size |
| Alt+Tab window switcher | INTEGRATION-TESTED | a2bb95e, traversal, reverse, cancel, minimized restore |
| Activity, explicit Home presets and folder search | INTEGRATION-TESTED | a2bb95e, live graphs, restart and renamed scope |
| PIT preemption of a pair of user ELFs | INTEGRATION-TESTED | a2bb95e, GDB alternating CR3, private stacks and desktop return |
| Anonymous blocking pipe for two user tasks | INTEGRATION-TESTED | 0cdebd5 and 93fa42c, writer timeout, early reader exit, channel reuse and frame recovery on BIOS and UEFI |
| Notes document and selection statistics | INTEGRATION-TESTED | 0cdebd5, Ctrl+I, Stats button, undo and dirty close in two guest sizes |
| Keyboard navigation in Settings | INTEGRATION-TESTED | 0cdebd5, focus, toggles, Storage and System |
| Queue overflow recovery for captured mouse and final Alt release | HOST-TESTED | 0cdebd5, mixed key and mouse events and wrapped ring |
| Wallpaper picker and preset restoration | INTEGRATION-TESTED | 141b374 through a901f63, selection, original pixels after cycling and Midnight after Home reboot |
| Terminal and Search presentation | INTEGRATION-TESTED | a901f63, prompt colors, clipping, scroll limits, result marker and Preview selection |
| [Desktop workflow](../ACCEPTANCE.md) | VERIFIED | a901f63, all 26 steps across setup, firmware boot, splash and desktop integration |
| Local v0.1 QEMU kit | VERIFIED | a901f63, matching independent release images, dual firmware, privilege tests and four checked files |
