# Issues and limits

## PWR-01 • OVMF shutdown hang • resolved in 990eabe

Running shutdown under OVMF logged a request but left QEMU running.
The fixed SeaBIOS port in arch/x86_64/platform.c was wrong under OVMF.
The kernel now reads the enabled PIIX4 base. The UEFI and desktop tests
check actual emulator exit under their respective firmware.

## Limits to keep in mind

- The Home disk uses synchronous writes. Input can queue during a save.
  Test data only. A failed first save may have no prior version to recover.
- The file and search APIs target bounded text. The clipboard holds one
  in-memory selection and has no host connection.
- Applications share the kernel and cannot be terminated independently
  if they block the event loop. Task Manager can request a normal close.

## DISP-01 • exact 1366x768 under QEMU std VGA • open, low severity

An experimental Limine ISO requesting 1366x768x32 produced 1024x768 under
SeaBIOS. Under OVMF the reported framebuffer was 1366 pixels wide but
the QMP capture measured 1360. Reproduce with that resolution in a
separate boot/limine.conf and compare the serial log to a screendump.
The observed mode mismatch depends on firmware and adapter. Investigate
exact mode support before adding this target to tests/resolutions.py.
Use 1280x720 for the default VM. The host renderer tests cover 1366x768.

## INPUT-01 • repeated confirmation • resolved in 0b28a41

A held Enter could open and accept a new overwrite or discard prompt.
A held Delete could close multiple tasks. Host regressions and QEMU
repeat sequences now check that these actions need fresh input. Notes
and Paint also check the target contents again on confirmation.

## Current display and drawing limits

A narrow display can cause two minimum-width snapped windows to overlap.
Paint reads its own fixed eleven-color XPM2 profile. A drawing takes
4,038 of the 4,095 bytes in a RAM file. General XPM files and other
image formats are unsupported.

## TEST-01 • stale QMP pointer after reboot • resolved in f759b1d

At 70ea75b both modes failed `make test-paint` after restoring Home.
The test clicked the type filter but the captured result remained on
Text. The harness kept the previous cursor location across a guest reset.
Desktop.wait_reboot now restores the center coordinates. A framebuffer
check verifies the next move before using the mouse to select Paint.

## INPUT-02 • Enter across windows • regression coverage in 61e3694

A held Enter can produce another key make after the first make launches
Notes. The desktop now tracks the receiving surface per key. In
`make test-search`, hold Enter on a preview and close Notes. Its text
must be clean and close without a discard dialog. A held Enter that
started in the editor still repeats there.

## Bundled programs

Only the five embedded ELFs run at user privilege. The launcher runs
one or two tasks synchronously. The desktop waits until both finish.
Each task is charged for PIT interrupts in user mode. The word counter accepts a single snapshot and
counts newline bytes, so a final unterminated line adds no newline.

## INPUT-03 • dropped releases during queue overflow • host regression in 0cdebd5

Evicting the last mouse release could leave drag capture active until
another packet arrived. An evicted final Alt break could similarly
strand the switcher. The decoder now delivers these releases ahead of
surviving events. Evicted motion, wheel deltas and ordinary keystrokes
remain lost. The host input suite forces overflow. Normal guest tests
exercise dragging and switching without forcing queue exhaustion.
