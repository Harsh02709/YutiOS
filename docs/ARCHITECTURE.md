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

## Guarded kernel mappings

After frame initialization the kernel checks four-level paging and EFER.NXE.
It attaches one supervisor-only subtree to an unused PML4 entry in Limine's
active address space. A permanent 66-frame run holds the PDPT, directory and
64 leaf tables. The first 128 MiB at 0xffffc00000000000 is available to
vm_alloc. Each run maps zeroed, independently allocated frames as writable,
non-executable kernel data. Unmapped pages flank the rounded run. Adjacent
allocations may share a guard. A software bit identifies valid run starts.

vm_free removes translations and invalidates each TLB entry before releasing
the underlying frame. The single-CPU desktop calls these functions outside
interrupt handlers. The direct map still aliases physical memory. This
protects access through the new addresses and leaves the existing kernel
trust model in place. Pixel buffers now use this arena, so their memory
counts toward physical usage and no longer appears in the heap counters.

## Home storage

After IRQ setup the desktop initializes RAM files and probes the optional
QEMU ATA device. Loading and saving run on the same thread as the apps.
Files and Notes keep using the RAM API. See [Home snapshots](STORAGE.md)
for the disk format, validation, commit ordering and recovery rules.

## Application services

The guest text clipboard holds one bounded selection. Notes accepts
multiline text. Terminal and Search check capacity and reject control
characters before changing a line. Clipboard contents are separate from
the filesystem and have no host bridge. Files uses a separate path buffer.

The Task Manager view queries the window table on each event and reads
the same physical allocator counters as System. It calls the normal
launch and close paths. A close veto brings the app forward for the user
to decide. No per-process scheduling or resource accounting exists yet.

The QEMU PC power path checks the PIIX4 function at PCI 00:01.3 and reads
the firmware-configured power I/O base. The PM1 control register is four
bytes above that base. Shutdown tests require the emulator process to exit.

## Cooperative kernel workers

The boot CPU becomes worker 1 (Desktop) after the PIT starts. Two short-lived
probe workers verify the ABI and reclaim their stacks. The Clock worker
samples CMOS once a second and checks countdown expiry on each waking tick.
The desktop yields before handling input. It consumes the worker's cached
time and one-shot expiry flag and owns all painting and notifications.

The fixed eight-slot table in kernel/scheduler/workers.c holds scheduling
state. Advancing to the next ready slot takes at most eight checks. Sleep
uses unsigned elapsed ticks so a single counter wrap during a wait is safe.
Returning from a worker marks it finished. The next stack frees its guarded
32 KiB mapping. The permanent desktop stays runnable and uses HLT to wait
for interrupts. A blocking foreground handler delays other workers until
the next yield. There is no timer-driven preemption.

The NASM switch saves RBP, RBX and R12 through R15 on the outgoing stack.
Saving RSP therefore captures both those six registers and the return
address. A new zeroed stack ends with the same seven-word frame. Its first
return reaches worker_entry, which calls C with the SysV alignment. The
kernel uses integer registers only. IRQ entry preserves the interrupted
context independently. Scheduling is forbidden inside handlers or with
interrupts disabled. All workers share CR3, kernel privilege and memory.
