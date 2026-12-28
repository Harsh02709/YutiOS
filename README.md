# Yuti OS 0.1

Yuti is an independent x86-64 operating system led by Harsh. Its C17 kernel
boots through Limine, receives hardware interrupts, draws a desktop directly
into the framebuffer and runs native applications. Development happens on
[`finals`](https://github.com/Harsh02709/YutiOS/tree/finals). **QEMU only.**

![Yuti desktop with the sketched eclipse wallpaper, captured in QEMU](docs/screenshots/desktop.png)

The project connects low-level OS engineering to a working desktop. For
example, a keystroke in Notes passes through the PS/2 driver and event queue.
Saving the note updates a local inverted index. Search can then find the
note by a word in its contents, even with QEMU networking disabled.

## Build and try it

Use [Ubuntu or WSL2 prerequisites](docs/BUILD.md) or the
[rootless Debian cloud instructions](docs/CLOUD.md).

```sh
git clone --branch finals https://github.com/Harsh02709/YutiOS.git
cd YutiOS
make setup
make -j4
make test
make test-integration
make run
```

`make run` needs a graphical host. Headless tests save serial logs and
framebuffer images in `build/debug/`. Press **Alt+2** to launch Terminal,
try `sysinfo`, then follow the [demo](docs/DEMO.md). The default VM stores
files in RAM. Restarting clears them.

To keep files across restarts, use `make run-home` on Linux or WSL2.
Save the note in Home, then choose **Files → Storage → Save snapshot**.
Only explicit snapshots reach the dedicated 2 MiB virtual disk.
See the [storage guide](docs/STORAGE.md) or try `make test-storage` headlessly.

![Calculator and Terminal running in overlapping windows](docs/screenshots/calculator.png)

## What runs today

- An original higher-half ELF64 kernel, NASM interrupt entry, frame allocator,
  heap, PIT clock, PS/2 keyboard and mouse, RTC and serial diagnostics.
- A software compositor with window focus, stacking, movement, resizing,
  minimize, maximize and keyboard or edge snapping. Use Alt+Left or
  Alt+Right to place two windows side by side.
- Files, Terminal, Search, Calculator, Notes, System, Settings and Paint share a
  single kernel event loop. A trusted ring 3 boot check verifies address
  space changes and protection faults. Desktop apps still share privilege.
  The shell, text rendering and search target ASCII.
- Five trusted ELF64 programs run in ring 3. Try `run hello`, `run duet`
  for two timer-preempted tasks, `wc /docs/memory.txt` for word counts
  and `letters /docs/memory.txt` for a pair connected by a pipe.
- In Notes, **Ctrl+I** shows statistics for the current selection or the
  whole document, including edits you have yet to save. In Settings use
  Tab, Shift+Tab, the arrow keys and Enter to change preferences.
- Each RAM volume has 64 entries including directories and guides. Text files
  hold up to 4,095 bytes each. Search ranks prefixes and quoted phrases
  and filters by location and file contents. Use F3 for Text or Paint,
  F2 to preview a result and Esc to return. Try `in:docs keybaord` for
  an offline spelling suggestion. In Notes, Ctrl+H replaces
  every exact match in one undoable edit. In Files, Ctrl+F limits Search
  to the current folder and its descendants.
- Calculator uses fixed-point arithmetic with six decimal places. The
  Scientific tab includes logs, exponentials and trig functions. Choose
  degrees or radians with Ctrl+D. In Programmer, Ctrl+W cycles the
  bitwise width. Click a hex, octal or binary value to copy it, then
  paste it into Notes. Terminal and Search accept
  single-line pastes.
- Ctrl+Shift+Esc opens Task Manager in System. Inspect real frame usage,
  restore minimized applications or request a close. Press W for kernel
  workers, their states and context switches. In System Overview press P
  for display transfers and input interrupt rates.
- Alt+8 opens Paint. Try a rectangle, sample colors with Ctrl+click and
  save an 80×48 XPM2 drawing. Files sorts by name and size and shows
  properties with Ctrl+I. Reopen a drawing from Files or Search. Press V
  in Paint to browse saved drawings, zoom and pan without losing edits.
- Click the top-bar time or use Alt+C for daily notes, a calendar,
  stopwatch splits, a countdown and a one-time alarm.

![Scientific keypad at 800×600 with a degree calculation](docs/screenshots/scientific.png)

Run the complete suite with `make -j4 verify`. See [local test kits](docs/BUILD.md#local-qemu-test-kit) for `make package`. The [walkthrough](docs/CODE_WALKTHROUGH.md)
traces a note from the keyboard through the filesystem to a search result.
See the [learning path](docs/LEARNING_PATH.md) for exercises and source links.

## Engineering record

[Architecture](docs/ARCHITECTURE.md) · [Development](docs/DEVELOPMENT.md) ·
[Security](docs/SECURITY.md) · [Tests](docs/TESTING.md) ·
[Evidence](TEST_RESULTS.md) · [Feature status](FEATURE_MATRIX.md) ·
[Limitations](KNOWN_BUGS.md) · [Next task](NEXT_TASK.md) ·
[Checkpoint](checkpoints/LATEST.md)

Harsh created and leads Yuti OS. Implementation, testing, documentation and
the sketched illustration were developed with AI assistance. Limine v8.7.0
provides the bootloader and protocol header. Its license ships in the ISO.
[DejaVu](assets/DejaVu-LICENSE.txt) supplies glyph shapes. QEMU, GNU binutils,
GCC, NASM, Python, Pillow and xorriso are host tools.
