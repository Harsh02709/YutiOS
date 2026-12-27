# Yuti OS 0.1 • session 03 • finals • 2026-12-27T08:01:45Z

The latest implementation, tested build, verified boot and known working
commit is **effbc790b7fc9afd72dd413c0f20395c570a7a41**. This checkpoint
updates documentation only. Inspect the session with
`git diff --stat 85d4b83..effbc79`.

## Changes

- aeb86e3 added the primary IDE driver, Home snapshot format, recovery
  and QEMU launcher. See [Storage](../docs/STORAGE.md) for home_init,
  home_save, the on-disk layout and the explicit save requirement.
- 990eabe fixed PWR-01 by reading the enabled PIIX4 power base.
- db0553d added desktop/clipboard.c and four guest application clients.
- 5856221 added quoted substring matching, Home and Guides filters,
  graphical controls and a combined verification target.
- effbc79 added Task Manager to System. Ctrl+Shift+Esc opens it.
  Window close vetoes are respected, including minimized Notes.

## Verification and limits

Debug from a fresh source archive and release in the working checkout
both passed make verify. Both ISOs booted with SeaBIOS and OVMF.
The suites covered guarded memory and faults, interrupts, keyboard,
mouse, rendering, app workflows, two restarts with snapshots, corruption
fallback and shutdown. See [test evidence](../TEST_RESULTS.md).
No open failure in those runs. Host storage fault injection simulates
partial writes. Only dedicated disposable QEMU disks are supported.
The desktop runs on one CPU in one kernel address space.

## Resume

Read [the next task](../NEXT_TASK.md) for the Clock and Calendar panel,
files and acceptance checks. On the Debian cloud image follow
[the rootless setup](../docs/CLOUD.md). Run `make setup`, then
`make -j4 verify`. For the optimized build run
`make -j4 MODE=release verify`. The [component map](../docs/COMPONENT_MAP.md)
links each subsystem to its implementation and tests.
