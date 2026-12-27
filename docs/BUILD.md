# Build on Ubuntu / WSL2 or Debian x86-64

Install git, build-essential, binutils, nasm, xorriso, qemu-system-x86,
qemu-system-gui (for interactive use), gdb, ovmf, python3, python3-pil and
fonts-dejavu-core. On Debian 13 also install fonts-dejavu-mono. In the
checkout run:

```sh
make setup
make -j4
make test
make run
```

Use make debug for a paused guest and in a second terminal use
`gdb build/debug/yuti.elf -ex 'target remote :1234' -ex 'break kernel_main' -ex continue`.
For optimization use `make MODE=release test`. make clean clears build outputs.
Local tools and the pinned Limine checkout in .deps survive. All build rules
run from the repository root. Use CROSS=x86_64-elf- for a dedicated toolchain.
Native x86-64 GCC also works with the explicit freestanding flags and static
linker script. No host C runtime, red zone, SIMD, or physical disk is used.
The VM has one CPU, 256 MiB RAM, a CD-ROM and no network card.

For opt-in virtual storage on Linux or WSL2 use `make run-home`.
See [Home snapshots](STORAGE.md) for the dedicated test image and limits.
`make test-storage` uses independent temporary images in headless QEMU.

## Try a prebuilt ISO

With QEMU installed, save the ISO as `yuti.iso` and run this from the
directory containing it. This starts an offline, RAM-only guest with a CD.

```sh
qemu-system-x86_64 -machine pc -accel tcg -smp 1 -m 256M -vga std -nic none -boot d -cdrom yuti.iso -serial stdio
```

For the optional Home disk, use the repository launcher instead. It selects
a dedicated image and supplies the identity the kernel expects.
