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
| Settings | BOOT-TESTED | Preferences window displayed |
| Reboot and shutdown | INTEGRATION-TESTED | Second boot and QEMU process exit |
| Guarded kernel data mappings and desktop buffers | INTEGRATION-TESTED | 6c2641e, BIOS and UEFI, QEMU guard and NX faults |
| Optional IDE Home disk, snapshots, UI, search after reboot and fallback | INTEGRATION-TESTED | aeb86e3, QEMU and injected host failures, docs/STORAGE.md |
