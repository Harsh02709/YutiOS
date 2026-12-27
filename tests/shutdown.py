"""Verify that firmware-specific ACPI shutdown actually exits QEMU."""
import sys

from desktop import Desktop


def shutdown(iso, firmware=None):
    with Desktop(iso, firmware) as guest:
        guest.boot()
        assert "Home: RAM only" in guest.log(), guest.log()
        guest.key("alt-2")
        guest.wait("focus Terminal")
        guest.move(90, 240)
        guest.type("run hello\n")
        guest.wait("user ELF exited, frames recovered")
        guest.expect_text("uefi-hello" if firmware else "bios-hello",
                          "Hello from ring 3 at tick", region=(326, 478, 900, 498))
        guest.type("shutdown\n")
        status = guest.proc.wait(timeout=10)
        log = guest.log()
        assert status == 0 and "[PANIC]" not in log, log
        assert log.count("user ELF exited") == 1, log
        assert "Shutdown via QEMU PC ACPI" in log, log
        print(log, end="")
        print("PASS QEMU", "UEFI" if firmware else "BIOS", "boot, bundled ELF output and shutdown")


if __name__ == "__main__":
    shutdown(*sys.argv[1:])
