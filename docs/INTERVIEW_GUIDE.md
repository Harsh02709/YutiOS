# Yuti OS engineering interview guide

Use these questions to practice explaining a decision, its failure mode and
the evidence for it. The implementation targets a single offline QEMU PC.

## Boot and debugging

**What does Limine do before C runs?** It loads the ELF64 kernel, establishes
long mode and initial mappings, and supplies responses to the kernel's
requests. [The linker script](../arch/x86_64/linker.ld) keeps the request
markers and separates writable requests, executable code, read-only data
and writable state. [Entry assembly](../arch/x86_64/entry.asm) masks
interrupts, clears the direction flag and switches to a 128 KiB stack.
[The kernel](../kernel/main.c) starts serial output before checking the
boot information, making failed initialization easier to locate.

**How do you distinguish a broken kernel from a broken app?** Follow serial
markers from kernel entry through memory, paging, timer and desktop. If the
desktop is live, reproduce the input using [QMP](../tests/desktop.py) and
inspect a framebuffer capture. A command-completed log alone cannot confirm
that the right answer was drawn.

**Why can shutdown work in SeaBIOS yet hang under OVMF?** Firmware can
program different PM I/O bases. [shutdown](../arch/x86_64/platform.c)
checks the expected PIIX4 device and enabled range, then writes to PMBASE
plus four. The decisive check is a successful QEMU process exit after the
guest command. A serial message proves only that execution reached the log.

## Interrupts, memory and graphics

**Why push a synthetic zero for some exceptions?** The CPU supplies an
error code for a general protection fault but omits one for an invalid
opcode. [The vector stubs](../arch/x86_64/vectors.asm) normalize the stack
so the C handler reads the same register and instruction offsets in both
cases. Double faults have a separate interrupt stack in the TSS.

**What closes the race between checking the queue and sleeping?**
`platform_idle` masks interrupts while checking pending events. If empty,
it executes `sti` immediately followed by `hlt`. The processor delays
maskable interrupt delivery through the following instruction, so a pending
IRQ wakes the sleeping CPU. The handler can queue input without drawing.

**Why might a large heap allocation fail despite ample free memory?**
A new heap arena needs consecutive physical frames. A guarded virtual
buffer can assemble consecutive addresses from scattered frames. Both
still need enough total memory. A freed translation must be invalidated
before the frame is reused.

**Which fields identify a page fault?** In [the exception tests](../tests/exception.py),
vector 14 identifies the fault, RIP identifies the instruction and CR2
holds the faulting linear address. The lower-guard write reports error 2,
the upper-guard read reports 0, and fetching from a present non-executable
buffer reports 0x11. GDB triggers the cases in separate disposable guests.

**Why can the first screen row look correct while later rows drift?**
A tightly packed source and a padded destination have different strides.
Check `present` in [render.c](../graphics/render.c) and reproduce with a
padded pitch in [the host graphics tests](../tests/unit/graphics.c).

## Files, search and applications

**Does saving a note guarantee it will survive reboot?** Ctrl+S in Notes
writes RAM. On an attached [Home disk](STORAGE.md), explicitly snapshot
the saved Home files. The guest invalidates the inactive header, writes
the body and publishes the final header with a flush after each stage.
A failed first snapshot can leave no valid copy. CRC-32 checks accidental
damage. It provides no confidentiality or proof of origin.

**How does search avoid false matches after a rename?** Remove the old
path and text postings before modifying the entry. Reinsert the new path
and text. Intersect prefix masks to get candidates, then verify each
required term. Two words can share all eight indexed prefix bytes and
still have different endings. [Search tests](../tests/unit/search.c)
exercise this distinction and reloading from snapshots.

**Why does 0.1 + 0.2 produce 0.3?** The calculator adds 100,000 and 200,000
scaled units exactly. Fixed precision also limits the range and rounds
intermediate results. The parser rejects excess nonzero decimal digits
and records the first error. `calc_eval` reports success separately from
the output string.

**What happens if an application blocks?** Apps share the kernel's
privilege level, address space and desktop loop. The PIT counts ticks
but does not preempt an app to run another. Long operations delay event
processing. Breaking work into bounded steps could improve responsiveness.
Process isolation would additionally require protection boundaries and
a controlled path into the kernel.

## Practice checks

Work from the repository root with the [build prerequisites](BUILD.md).
Keep disk experiments inside the disposable fixtures in `make test-storage`.

1. Extend [the input tests](../tests/unit/input.c) with a full keyboard
   queue. Feed two bytes of a mouse packet, then the third. Verify that
   only the third byte causes a drop and the new mouse event is last.
2. Put `night sky` in two files, once in a name and once in a body. Assert
   that `in:home "ight sky"` returns the filename first. Rename that file
   and verify the remaining body offset.
3. Add calculator assertions for `1/3*3` and `3/3`. Run `make test-unit`
   for all three exercises. Explain which operation caused rounding.
4. Run `make test-exceptions`. Compare the lower and upper guard logs
   under `build/debug/` with the live buffer bounds in the test. Predict
   which error bit would change for a write to the upper guard.
5. Run `make test-storage`. Trace the recovered generation back to the
   intentionally damaged slot in [the workflow](../tests/storage.py).
   Explain why automatic repair would complicate recovery.

See [Algorithms](ALGORITHMS.md) for costs and [Testing](TESTING.md) for
the full set of host and guest checks.

**Why give a word counter bytes instead of a filename?** The shell already
knows how to resolve a path and reject a directory. The embedded program
only needs read access to a bounded byte sequence. An unsigned index
crosses the call gate and the kernel checks it before reading. That keeps
path traversal and shared pointers outside the interface. It costs one
trap per byte. A production design would compare that cost to a mapped
read-only buffer with an explicit lifetime.

**How can a cached search result become unsafe?** A deleted entry can be
reused for a different file. The Search window checks the current index
revision before dereferencing cached hits, and a preview keeps a path
instead of a stable row number. Try removing a previewed file, then
creating a different hit before returning to the window.
