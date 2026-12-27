"""Observe a real CPL and CR3 transition using read-only GDB breakpoints."""
from pathlib import Path
import re
import subprocess
import sys
import tempfile

from desktop import Desktop


def verify(iso):
    image = Path(iso).resolve()
    with tempfile.TemporaryDirectory(dir=image.parent) as tmp:
        sock = Path(tmp) / "debugger"
        flags = ("-S", "-gdb", f"unix:{sock},server=on,wait=off")
        with Desktop(image, extra_args=flags, log_name="privilege.log") as guest:
            cmd = ["gdb", "--batch", "-nx", "-iex", "set auto-load off",
                   str(image.with_suffix(".elf")), "-ex", f"target remote {sock}"]
            for location in ("probe_enter", "0x400000", "probe_trap", "scheduler_init"):
                cmd += ["-ex", "thbreak *" + location, "-ex", "continue", "-ex",
                        'printf "sample=%lx,%lx,%lx,%lx,%lx\\n",$cs,$ss,$cr3,$rip,$rsp']
            cmd += ["-ex", "detach"]
            log = subprocess.run(cmd, capture_output=True, text=True, check=True, timeout=35)
            records = [[int(n, 16) for n in row.split(",")] for row in
                       re.findall(r"sample=([0-9a-f,]+)", log.stdout)]
            assert len(records) == 4, (log.stdout, log.stderr)
            before, user, trap, after = records
            assert before[:2] == after[:2] == [8, 16], records
            assert user[:2] == [0x33, 0x2b] and user[3:] == [0x400000, 0x404000], records
            assert before[2] == after[2] and before[2] != user[2] == trap[2], records
            assert trap[0] == 8 and 0xffffc00000000000 < trap[4] < 0xffffc00008000000, records
            guest.boot()
            print("PASS CPL 0 to 3, private CR3, guarded supervisor stack and original CR3 restored")
            guest.key("alt-2")
            guest.move(90, 240)
            guest.type("run other\n")
            guest.expect_text("elf-refusal", "Only the bundled hello program")
            assert "user ELF exited" not in guest.log()
            for count in range(1, 4):
                guest.type("run hello\n")
                guest.wait("user ELF exited, frames recovered", count)
            guest.expect_text("elf-program", "Hello from ring 3 at tick")
            guest.type("calc 73+8\n")
            guest.expect_text("elf-return", "= 81")
            assert guest.log().count("user ELF exited") == 3
            print("PASS bundled ELF output, three launches, unknown program refusal and shell return")


if __name__ == "__main__":
    verify(sys.argv[1])
