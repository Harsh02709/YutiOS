# Continue from 6fc97e1 or later

Fetch finals and inspect the latest checkpoint and workflow results first.
Check [the alarm jobs](https://github.com/Harsh02709/YutiOS/actions/runs/52164644680)
and repeat `make test-clock` if needed. Inspect the actual compact popup
in the alarm-midnight and alarm-latched captures.

Next, add Ctrl+H to apps/notes/notes.c. Use apps/dialog.h for the two
fields and commit replacements as one revision. Preserve the original
text and redo history on overflow or cancel. Exercise the RAM file,
one undo and redo, held Enter, and reopen through Search in
tests/unit/files.c and tests/desktop.py. Retain the 4,095-byte limit.

Run `make setup`, `make -j4 verify`, `make -j4 MODE=release verify`
and `make package` from committed HEAD. See docs/BUILD.md. Keep the
guest offline and never point the emulator at physical storage.
