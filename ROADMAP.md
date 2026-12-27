# Dependency order

The detailed backlog lives in [MASTER_PLAN.md](MASTER_PLAN.md). Within each
row use the requirements in the cited sections. Recheck §43 end to end.

| Priority | Work | Sections |
|---|---|---|
| A | Reproducible build, Limine, kernel, serial, allocator, exceptions, IRQs, branded boot and boot tests | 12–15,18,38 |
| B | Timer, keyboard, mouse, event delivery, RAM filesystem, shell | 16–17,26 |
| C | Renderer, desktop, dock, windows, widgets and application lifecycle | 19–25 |
| D | Offline search, calculator, explorer, notes, system information and settings | 27–32 |
| E | Richer window operations, animations, advanced search/math, clipboard, persistent virtual disk and extra apps | 17,22–24,27–28,33 |
| F | Scheduling, isolation, user mode, ELF applications, networking and other drivers | 34–37 |
| G | Regression, measurement, accessibility, design review, learning, demo and release | 38–46 |

Security, tests, documentation and visual inspection accompany every phase.
