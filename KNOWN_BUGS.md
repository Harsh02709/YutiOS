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
