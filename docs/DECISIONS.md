# Engineering decisions

- Keep project code freestanding C17, with NASM for CPU transitions. Start
  with a single x86-64 core in QEMU. A modular monolithic design avoids early
  IPC dependencies. Kernel programs share the same trust boundary for now.
- Pin Limine and use its framebuffer and memory map instead of maintaining a
  second bootloader. Keep diagnostic text off the splash through COM1.
- Preserve the original directive verbatim. Mutable evidence and immediate
  work live in separate files so the next session can identify changes.
