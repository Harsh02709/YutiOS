"""Verify the requested Limine mode, real pixels, dock and maximized windows."""
from pathlib import Path
import sys

from desktop import Desktop


def check(iso):
    mode = Path(iso).stem.removeprefix("yuti-")
    width, height = (int(n) for n in mode.split("x"))
    with Desktop(iso, resolution=(width, height)) as d:
        d.boot()
        frame = d.shot("desktop")
        assert frame.getpixel((width // 2, height // 2)) == (245, 242, 236)
        d.click(width // 2 + 112, height - 43)  # System dock icon
        d.wait("focus System")
        d.move(width - 56, height // 2)
        d.expect_text("system", f"{width} x {height}   RGB32", 1)
        d.key("alt-ret")
        d.wait("maximize System")
        d.expect_text("maximized", "Open applications", 1, threshold=92,
                      region=(20, 412, 196, 460))
        d.click(width - 26, 59)  # Close at the maximized upper-right corner
        d.wait("close System")
        print(f"PASS {mode} desktop, dock click, System resolution and maximize", flush=True)


if __name__ == "__main__":
    for image in sys.argv[1:]:
        check(image)
