# Feature status

Use §39 classifications. Every uncited subfeature of the detailed backlog
in MASTER_PLAN.md is PLANNED.

| Capability | Status | Evidence |
|---|---|---|
| Shared finals branch | VERIFIED | Remote matched initial main |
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
