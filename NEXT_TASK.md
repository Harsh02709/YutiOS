# Next integration for developer 4

Continue priority E with a native Clock and Calendar view. The existing
top bar already reads the RTC. A clock panel can use that path and the
monotonic PIT ticks without requiring scheduling or new drivers.

1. Fetch `finals` and check the latest checkpoint. For a fresh Debian cloud
   image follow [CLOUD.md](docs/CLOUD.md). Run `make setup` and
   `make -j4 verify` on the baseline. Use only offline QEMU guests.
2. Inspect `desktop/panels.c`, `desktop/windows.c`, `desktop/shell.h`,
   `include/yuti/platform.h`, `arch/x86_64/system.c` and
   `arch/x86_64/platform.c`. Preserve existing dock positions and shortcuts.
3. Open a live date and time panel from the clock. Use the Settings 12/24
   hour choice and handle unavailable RTC readings. Add month navigation,
   today, a stopwatch and countdown. Base durations on elapsed ticks and
   derive the display from current time so missed redraws do not cause drift.
4. Test month lengths, leap years, year rollover, pause, resume and reset
   with host fixtures. Exercise the panel in QEMU with keyboard and mouse.
   Check that elapsed time advances while a different app has focus and
   that countdown completion notifies once. Verify the panel at minimum size.
5. Run `make -j4 MODE=release verify` as well as debug checks. Inspect
   actual captures, update tests and checkpoint, then verify the remote.
   Keep the default RAM volume, offline search and Home format compatible.
