# Continue desktop integration

Recover finals at 058622b or later and inspect git status. Add window
snapping in desktop/windows.c, with preview, restoration and minimum
sizes. Integrate native Paint with the dock, Files, Search and Home.
Test actual drawing, undo, rollback on a dirty close and reopening the
saved file in QEMU. Preserve RAM-only boot. Inspect the captures and run
make setup, make -j4 verify and make -j4 MODE=release verify. See
docs/CLOUD.md for this host. Next measure redraw costs and reduce work
hidden by solid windows.
