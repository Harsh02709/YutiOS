# YUTI OS 0.1 • in development

A single-core x86-64 modular monolithic kernel boots from a Limine hybrid ISO
in QEMU. A private stack, serial port, HHDM-backed allocator, CPU tables,
legacy PIC and PS/2 paths initialize. Timer IRQs confirmed. The kernel waits
in HLT after startup. The RAM volume, search, shell and calculator are
host-tested separately. Next integrate graphics, input and native apps.
See docs/BUILD.md and checkpoints/LATEST.md.
