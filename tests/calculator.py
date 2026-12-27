"""Use the on-screen scientific keypad and match the guest display glyphs."""
import sys

from desktop import Desktop


def workflow(iso, resolution):
    width, height = resolution
    with Desktop(iso, resolution=resolution, log_name=f"calc-{width}.log") as d:
        d.boot()
        d.key("alt-4")
        d.wait("focus Calculator")
        x = (width - 410) // 2
        y = max(40, (height - 44 - 478) // 2) + 38
        w, h = 386, min(height - 162, 440)
        display = (x + 12, y + 40, x + 398, y + 102)

        def key(column, row):
            d.click(x + 12 + (2*column+1)*(w+5)//14 - 2,
                    y + 140 + (2*row+1)*(h-147)//12 - 2)

        def result(name, expected):
            d.expect_text(name, expected, 4, similarity=0.985, region=display)

        def angle(name, unit):
            d.expect_text(name, unit, 0, threshold=90, region=display)

        d.click(x+158, y+19)  # Scientific
        angle("science-radians", "RAD")
        key(2, 5)  # Deg
        angle("science-degrees", "DEG")
        key(0, 0)  # sin(
        key(5, 4)  # 3
        key(3, 5)  # 0
        key(4, 1)  # )
        key(6, 5)  # =
        d.move(80, 200)
        result("science", "0.5")
        d.expect_text("science", "sin(30)", 1, threshold=95, region=display)
        key(0, 1)  # asin wraps the previous result
        d.key("ret")
        result("science-inverse", "30")
        d.key("ctrl-d")
        angle("science-toggle", "RAD")
        d.key("ret")
        result("science-inverse-rad", "0.523599")

        d.click(x+350, y+19)  # the two most recent entries use different units
        d.expect_text("science-history", "RAD", 0, threshold=90,
                      region=(x+12, y+140, x+94, y+185))
        d.expect_text("science-history", "DEG", 0, threshold=90,
                      region=(x+12, y+188, x+94, y+236))
        d.click(x+130, y+209)
        angle("science-recall", "DEG")
        d.key("ret")
        result("science-recalled", "30")
        d.type("tan(90)\n")
        d.expect_text("science-pole", "Undefined tangent", 4, channel="R", region=display)
        d.key("esc")
        key(1, 2)  # log(
        d.type("1000)\n")
        result("science-log", "3")
        d.type("ln(exp(2))\n")
        result("science-exp", "2")
        d.key("alt-2")
        d.type("calc sin(30)\n")
        d.wait("terminal command complete")
        d.expect_text("science-terminal", "= -0.988032")
        print(f"PASS {d.mode} scientific keypad, units, inverse, history, domain, logs and shell radians",
              flush=True)


if __name__ == "__main__":
    workflow(sys.argv[1], (1280, 720))
    workflow(sys.argv[2], (800, 600))
