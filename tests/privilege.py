"""Observe a real CPL and CR3 transition using read-only GDB breakpoints."""
from pathlib import Path
import re
import subprocess
import sys
import tempfile

from desktop import Desktop


def verify(iso):
    image = Path(iso).resolve()
    with tempfile.TemporaryDirectory(prefix="yuti-") as tmp:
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
            last = (326, 478, 900, 498)
            guest.type("wc nowhere\n")
            guest.expect_text("wc-missing", "wc: not found", region=last)
            guest.type("wc /docs\n")
            guest.expect_text("wc-directory", "wc: is a directory", region=last)
            assert guest.log().count("user ELF exited") == 3
            guest.type("write sample.txt one two three\nwc sample.txt\n")
            guest.wait("user ELF exited, frames recovered", 4)
            guest.expect_text("wc-short", "0 lines, 3 words, 13 bytes", region=last)
            guest.type("touch blank\nwc blank\n")
            guest.wait("user ELF exited, frames recovered", 5)
            guest.expect_text("wc-empty", "0 lines, 0 words, 0 bytes", region=last)

            # Build a maximum-length RAM file using the actual guest
            # clipboard. Doubling 3 bytes around a LF ten times gives 4095.
            guest.key("alt-5")
            guest.type("a\nb")
            for _ in range(10):
                for key in ("ctrl-a", "ctrl-c", "ctrl-end", "ret", "ctrl-v"):
                    guest.key(key)
            guest.key("ctrl-s")
            guest.type("full.txt\n")
            guest.key("alt-f4")
            guest.wait("close Notes")
            guest.type("wc full.txt\n")
            guest.wait("user ELF exited, frames recovered", 6)
            guest.expect_text("wc-full", "2047 lines, 2048 words, 4095 bytes", region=last)
            guest.type("run hello\n")
            guest.wait("user ELF exited, frames recovered", 7)
            guest.expect_text("elf-after-wc", "Hello from ring 3 at tick", region=last)
            guest.type("calc 73+8\n")
            guest.expect_text("elf-return", "= 81", region=last)
            assert guest.log().count("user ELF exited") == 7
            assert "full.txt" not in guest.log() and "one two three" not in guest.log()
            print("PASS seven ELF launches, refusal, empty and full wc inputs, isolation and shell return")


if __name__ == "__main__":
    verify(sys.argv[1])
