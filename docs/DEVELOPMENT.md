# Extending Yuti OS

Start with [AGENTS.md](../AGENTS.md), [the directive](../MASTER_PLAN.md)
and [the latest checkpoint](../checkpoints/LATEST.md). Inspect local work,
fetch `origin/finals` and compare commits before integrating. Preserve other
developers' changes. Use the existing checkout and one integration writer.
Follow [Build](BUILD.md) or [Cloud](CLOUD.md) from the repository root.

## Add a native app

1. Put C17 sources under `apps/<name>/`. Make discovers `apps/*/*.c`.
   Use the freestanding interfaces under `include/yuti/`. Kernel builds
   use integer registers, no red zone and no host C library.
2. In [ui.h](../include/yuti/ui.h), append the app before `APP_COUNT` and
   declare its `bool` handler taking `struct ui_event` by value. Register
   the name, handler, default and minimum content sizes in the `apps` table
   in [windows.c](../desktop/windows.c). The shell adds the title bar.
3. Keep the dock mask order and count in [assets.py](../scripts/assets.py)
   aligned with the enum. The renderer reads wallpaper dimensions immediately
   after the icon array. Test the launcher, numeric shortcuts, Task Manager
   and dock coordinates after changing the app count.
4. Draw within `e.area` using absolute screen coordinates. Restore any
   additional clip after drawing. Handle input through `KEY`, `CLICK`,
   `DRAG`, `RELEASE` and `SCROLL`. A drag can leave the content area.
   Clamp coordinates before indexing a canvas or text buffer. Return false
   on `CLOSE` to prompt for unsaved edits. Exercise both cancel and discard.
5. Use [fs.h](../include/yuti/fs.h) on the desktop thread. File entries and
   search hits are borrowed until the next mutation. Keep an owned path
   and reopen the file after changes. Check every status. The RAM volume
   admits 64 entries including directories, with 4,095 text bytes per file.
   See [Storage](STORAGE.md) for the separate snapshot step.

## Add a cooperative worker

Follow [Clock](../apps/clock/panel.c) and [scheduler.h](../include/yuti/scheduler.h).
Start after `scheduler_init()`. The eight slots include Desktop. A successful
`worker_start(name, fn, arg)` returns a nonzero worker ID. Handle zero as
failure. Keep the name and argument alive until the worker returns. They
are borrowed pointers. Each new worker has a guarded 32 KiB stack.

Do a bounded amount of work, publish a complete sample, then call
`worker_sleep(delay)` in PIT ticks or `worker_yield()`. For timeouts that
can change, follow Clock and use `worker_wait_until(mask,deadline)`.
Another worker or the desktop can signal a live worker ID with
`worker_notify(id,bits)`. Repeated bits coalesce. Desktop stays
runnable and consumes samples between yields. Keep painting, notifications,
clipboard and file operations on Desktop. Never schedule inside an IRQ,
with interrupts disabled or while holding a critical section. Return from
the worker to let the scheduler reclaim its stack after switching away.
Use **Ctrl+Shift+Esc**, then **W**, to inspect live worker IDs and switches.

## Verify and hand off

Add host assertions in `tests/unit/` and register the target in `UNIT_SUITES`
in the Makefile. For guest behavior use [Desktop](../tests/desktop.py) to
inject input and check rendered output. Add the target to the serial
`verify` loop. Test the minimum display and the default 1280×720 mode.

```sh
make setup
make -j4 verify
make -j4 MODE=release verify
```

Inspect actual logs and captures in `build/debug/` and `build/release/`.
See [Testing](TESTING.md) for focused checks. Commit the tested code first,
then record its hash, evidence, limitations and next task. Fetch and
inspect changes before pushing directly to `finals`. Compare local HEAD
with `git ls-remote origin refs/heads/finals` after the push.
