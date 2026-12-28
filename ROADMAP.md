# Yuti OS development milestones

The [feature matrix](FEATURE_MATRIX.md) identifies which checks cover each
capability. The [desktop checklist](docs/ACCEPTANCE.md) defines the v0.1
workflow.

| Area | Implemented in v0.1 |
|---|---|
| Boot and kernel | Limine, serial, allocator, exceptions, interrupts and boot tests |
| Input and files | Timer, keyboard, mouse, events, RAM filesystem and shell |
| Desktop | Renderer, dock, window management and application lifecycle |
| Apps | Offline Search, Calculator, Files, Notes, System, Settings, Terminal and Paint |
| Desktop tools | Snapping, clipboard, animation, clock and optional Home snapshots |
| Scheduling | Cooperative kernel workers and five trusted user programs |
| Verification | Host tests, BIOS and UEFI guests, desktop workflow and reproducible local kit |

The [next systems milestone](NEXT_TASK.md#future-work) is keeping the desktop
responsive while a bundled job runs. General application loading, networking
and physical hardware support remain outside v0.1.
