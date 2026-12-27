# Continue directly on finals

Fetch the latest tip. Check [the Search preview jobs](https://github.com/Harsh02709/YutiOS/actions/runs/52171820881).
Inspect the release captures for the guide and Paint file. Keep the
pointer reset in tests/desktop.py. Retain the full image comparison
in tests/paint.py.

Check that a held Enter cannot insert an extra newline as Search gives
focus to Notes. Guard repeats at the focus boundary in desktop/windows.c
and use repeat_key in tests/search.py. Preserve normal editor repeats.

Next extend the trusted ELF runtime with a second bundled program for
word counts. Reuse user/linker.ld, kernel/elf.c, arch/x86_64/program.c,
the guarded stack, the PIT deadline and the read-only code mapping.
Test command parsing, missing files, a full-length input, recovery and
a later hello launch in both firmware modes. Keep execution synchronous.

Use `make setup`, `make -j4 verify`, `make -j4 MODE=release verify` and
`make package` from committed HEAD. See docs/BUILD.md. Only use disposable
virtual disks in QEMU. Recheck the branch before a direct push.
