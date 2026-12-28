# Yuti OS v0.1

[![Verify Yuti OS](https://github.com/Harsh02709/YutiOS/actions/workflows/verify.yml/badge.svg?branch=main)](https://github.com/Harsh02709/YutiOS/actions/workflows/verify.yml?query=branch%3Amain)

Yuti OS is a standalone x86-64 operating system led by **Harsh**. It boots
from a live ISO into a desktop with eight apps. The C17 kernel manages
memory, handles interrupts and draws the screen in software. Limine loads
the kernel directly. The guest runs offline without Linux or a hard drive.

**[Watch the 28-second QEMU demo](https://raw.githubusercontent.com/Harsh02709/YutiOS/main/docs/Yuti-OS-Tour.mp4)** ·
**[Read the 18-page study guide (PDF)](docs/Yuti-OS-Study-Guide.pdf)** ·
[Run in a VM](#run-in-a-vm) · [Browse the code](docs/COMPONENT_MAP.md) ·
[Known limits](KNOWN_BUGS.md)

![The Yuti launcher over a pencil sketch of a lake and an eclipse, captured in QEMU](docs/screenshots/desktop.png)

## Where to start

| Explore | Start here | What to look for |
|---|---|---|
| Boot | [Assembly entry](arch/x86_64/entry.asm) and [C entry](kernel/main.c) | How the first stack, memory map and display come together |
| Desktop | [Window manager](desktop/windows.c) and [renderer](graphics/render.c) | How a key reaches an app and pixels reach the screen |
| Files | [RAM storage](filesystem/ramfs.c) and [search](filesystem/search.c) | How saving a note changes search results |
| User programs | [Program loader](arch/x86_64/program.c) and [pipe](kernel/pipe.c) | How two isolated programs exchange bytes |
| Verification | [Host tests](tests/unit) and [QEMU tests](docs/TESTING.md) | How a test reads real guest output and checks shutdown |

**Languages and tools** · C17, x86-64 assembly (NASM), GNU linker scripts,
Python, shell, GNU Make, GCC, GDB and QEMU. The [documentation index](docs/README.md)
connects each topic to a small experiment.

## Run in a VM

Use **QEMU** with an x86-64 PC, one CPU, 256 MiB RAM and standard VGA.
Mount the ISO as a virtual CD and boot from it. SeaBIOS and OVMF with
Secure Boot disabled are the tested firmware options. Other hypervisors
are unverified.

Download **YUTI-OS-v0.1-QEMU-kit** from the artifacts of a successful
[main build](https://github.com/Harsh02709/YutiOS/actions/workflows/verify.yml?query=branch%3Amain)
while available, or [build from source](#build-and-run). Extract the kit
and follow [QUICKSTART.txt](docs/QUICKSTART.txt) to check its hashes.
From the extracted directory run

```sh
qemu-system-x86_64 -machine pc -accel tcg -smp 1 -m 256M -vga std -nic none -boot d -cdrom YUTI-OS-v0.1.iso -serial stdio
```

The guest runs offline. Files are lost when the VM restarts unless you
use a dedicated [Home snapshot disk](docs/STORAGE.md). Keep physical disks
disconnected.

## Follow one file through the OS

Press **Alt+2** for Terminal. Run these commands in a fresh guest.

```text
run hello
write sky.txt winter solstice
letters sky.txt
```

The first program prints its privilege level and tick count. The next
command creates a file and updates an inverted index. The last launches
two user programs connected by a blocking pipe. They report **14 letters**
and **10 distinct letters**.

Press **Alt+3**, search for `solstice` and press **Enter**. In Notes,
**Ctrl+I** calculates the same statistics. Select a few characters and
repeat to analyze just the selection. The [code walkthrough](docs/CODE_WALKTHROUGH.md)
traces the path from a keyboard interrupt to a search result.

![Terminal shows the ring 3 greeting and letter counts beside a scientific calculation in degrees](docs/screenshots/calculator.png)

## Build and run

Use [Ubuntu or WSL2 prerequisites](docs/BUILD.md) or the
[rootless Debian instructions](docs/CLOUD.md).

```sh
git clone https://github.com/Harsh02709/YutiOS.git
cd YutiOS
make setup
make -j4
make test
make run
```

`make run` starts the graphical VM with the ISO you built.

| To reproduce | Command |
|---|---|
| Headless desktop workflow, captures and shutdown | `make test-integration` |
| Host and guest tests in both modes | `make -j4 verify` then `make -j4 MODE=release verify` |
| [Record the desktop](docs/DEMO.md#record-a-guest-tour) with FFmpeg | `make MODE=release record` |
| [Build a local kit](docs/BUILD.md#local-qemu-test-kit) from committed HEAD | `make package` |

## Inside the desktop

Open Settings with **Alt+7** and select **Wallpaper**. The three finishes
use the same lake drawing. Midnight brings out the pencil lines against
a dark sky. A saved preset can travel with a Home snapshot.

![Midnight selected in the native wallpaper picker in QEMU](docs/screenshots/wallpaper.png)

<details>
<summary>Kernel, applications and keyboard shortcuts</summary>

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

</details>

The graphical apps share kernel privilege. Five trusted ELFs run in ring 3
with their own address spaces. The desktop waits during a launch. v0.1
does not support third-party programs, guest networking or installation on
physical machines. See the [security boundaries](docs/SECURITY.md).

## Engineering record

[Feature status](docs/records/FEATURE_MATRIX.md) · [Verification](docs/TESTING.md) ·
[Development](docs/DEVELOPMENT.md) · [Study exercises](docs/LEARNING_PATH.md) ·
[Interview guide](docs/INTERVIEW_GUIDE.md) · [Change log](CHANGELOG.md) ·
[Checkpoint](checkpoints/LATEST.md)

Limine v8.7.0 provides the bootloader and protocol header. Its license ships in the ISO.
[DejaVu](assets/DejaVu-LICENSE.txt) supplies glyph shapes. QEMU, GNU binutils,
GCC, NASM, Python, Pillow and xorriso are host tools.
