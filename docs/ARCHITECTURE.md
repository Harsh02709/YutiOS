# From power-on to a searchable note

```text
SeaBIOS or OVMF -> Limine -> _start -> kernel_main
                                  |-> COM1 diagnostics
                                  |-> memory map / HHDM -> frames -> heap
                                  |-> RGB framebuffer -> splash -> cached wallpaper
                                  |-> GDT / TSS / IDT -> PIC -> PIT and PS/2
                                  '-> desktop loop
                                        |-> focus, capture, input events
                                        |-> native apps -> RAM files -> prefix index
                                        '-> clipped backbuffer -> display
```

The linker places the kernel at 0xffffffff80000000. It keeps the writable
Limine requests, executable code, read-only constants and writable state
in separate page-aligned segments. Limine enters long mode and provides
the initial page tables. The assembly entry switches to a private 128 KiB
stack. C uses the SysV ABI with no red zone, vector state or host runtime.

Only Limine usable intervals reach the frame allocator. Descriptors live
inside each interval. Page zero, partial pages and metadata are excluded.
The higher-half direct map (HHDM) gives the CPU an address for each physical
frame. The heap obtains contiguous runs, splits blocks, coalesces neighbors
and returns fully free runs. The desktop owns its pixel buffers for the boot.

Hardware IRQs only update counters and queues. The main loop drains events,
routes text to the focused app and captures a pointer drag until release.
Apps share privilege and the filesystem. One window per app is tracked in
a fixed table. A compact z-order list contains only visible windows. A close
can be vetoed, for example by a dirty Notes document. The idle path checks
the input queue with interrupts masked before STI and HLT.

The compositor draws in RGB into kernel RAM, clips app painting to its
content rectangle and copies rows using the bootloader pitch. The native
renderer reads coverage masks generated from DejaVu and vector dock symbols.
The original sketch is resampled during initialization. Storage, input,
display and power behavior is targeted to the QEMU PC configuration.
