# Next integration

Resume on finals from df7600b or newer. Inspect kernel/main.c,
memory/paging.c, arch/x86_64/vectors.asm, desktop/windows.c and
apps/clock/panel.c. Integrate a small cooperative kernel scheduler on
guarded stacks after PIT startup. Keep the desktop interrupt-driven and
use the worker API to refresh time and deliver countdown completion.
Keep application windows and worker IDs distinct. Verify registers, ABI
alignment, round-robin ordering, wake after wrap, stack reclamation, task
visibility and timer notifications with and without the panel open.
Follow docs/CLOUD.md and run make setup, make -j4 verify and
make -j4 MODE=release verify. Then continue priority E with snapping
and an original native drawing application.
