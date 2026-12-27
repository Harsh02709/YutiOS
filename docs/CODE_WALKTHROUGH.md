# Trace a note through the system

## 1. Boot into the desktop

[Limine](../boot/limine.conf) reads the ELF. Its entry address comes from
[linker.ld](../arch/x86_64/linker.ld). The four loadable segments separate
the boot requests, executable instructions, constants and writable state.
To inspect a build, run `readelf -lW build/debug/yuti.elf` and
`nm -u build/debug/yuti.elf`. The latter should print nothing.

The assembly entry sets a private stack before calling
[kernel_main](../kernel/main.c). Follow the serial markers through physical
memory, page tables, framebuffer, PS/2 and timer setup. A ticking clock is
evidence that the CPU delivered timer interrupts. The desktop initializes
session state and RAM files before attempting to restore Home.

## 2. Create a document

Open Files with Alt+1. A key travels from IRQ1 through
[dispatch_interrupt](../arch/x86_64/platform.c), the PS/2 byte reader
and decoder into a ring. The desktop drains it with `input_poll`.
The window manager handles global shortcuts before delivering an event to
the focused app. A click takes a second path through mouse packet decoding
and hit testing. For both input types `files_ui` receives an absolute
content rectangle.

Use Ctrl+N and enter a filename. In [Explorer](../apps/explorer/explorer.c),
`commit_dialog` checks for a conflict, uses `fs_touch` to create the file and
calls `open_document`. Notes loads its own copy. Typing changes the current
editor revision. Saving checks the original text against the current
file to catch edits made in Terminal.

## 3. Persist only saved work

Ctrl+S in Notes reaches `fs_write`. The RAM implementation removes old
postings, replaces text, updates the size and rebuilds the file's postings.
The editor can now be clean while Home still has changes in RAM.

In a `make run-home` guest, open Storage and save a snapshot. Follow
`home_save` through encoding, slot selection, flushes and readback in
[home.c](../filesystem/home.c). On reboot a successful restore recreates
the tree through `fs_mkdir` and `fs_write`. This reconstructs pointers and
postings for the current boot. See [the disk format](STORAGE.md).

## 4. Search and reopen

Type a phrase in double quotes in Search. Tab selects Home. The app sends
the scope and query to `fs_search`. The engine intersects candidate masks
and checks actual bytes and paths before ranking. Search computes a
snippet from the returned offset. The window manager clips drawing to
the content area. `present` copies the affected area to the framebuffer.
Enter calls the same `open_document` used by Files.

The [storage workflow](../tests/storage.py) drives these boundaries in
QEMU, including two guest restarts and recovery. The separate
[search test](../tests/search.py) compares a phrase against a document
with an extra word between the search terms.
