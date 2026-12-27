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
