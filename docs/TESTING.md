# Reproduce tests from the root

| Command | Evidence |
|---|---|
| make test-unit | Host assertions on runtime, memory, input, files, editor, search, calculator and graphics |
| make test-boot | New offline SeaBIOS guest, serial markers through desktop, one entry and no panic |
| make test-uefi | Same checks with OVMF. Set OVMF to an OVMF_CODE_4M.fd path if needed |
| make test-exceptions | GDB on private QEMU sockets triggers guest faults and checks vector, error, instruction address and registers |
| make test-integration | QMP injects actual key and mouse events. Checks framebuffer text against glyphs, app events, reboot and clean shutdown |
| make test-graphics | Integration plus host pitch, mask, clipping and rendering checks |

`make test` runs host suites and BIOS boot. Use `MODE=release` to test optimized
code. Check the command exit status and current build directory. Run boot and
integration serially as both write serial.log. Frame captures use the default
1280x720 mode. The error tests intentionally panic separate guests and never
write faulting code to the ELF. Only disposable VMs are supported.
