"""Drive exact and scoped Search through the desktop and shell."""
import sys

from desktop import Desktop


def workflow(iso):
    with Desktop(iso, log_name="search-queries.log") as d:
        d.boot()
        d.key("alt-2")
        d.type("write first.txt keyboard interrupts today\n")
        d.type("write second.txt keyboard and interrupts\n")
        d.type('search type:text in:home "keyboard interrupts"\n')
        d.wait("terminal command complete", 3)
        d.expect_text("search-terminal", "/home/Harsh/first.txt")
        d.key("alt-f4")
        d.wait("close Terminal")

        d.key("ctrl-spc")
        d.wait("focus Search")
        d.move(1100, 420)
        d.type('"keyboard interrupts"')
        d.expect_text("search-phrase", "2 results", 0, threshold=92, similarity=0.995)
        d.key("tab")
        d.expect_text("search-home", "first.txt", 2)
        d.expect_text("search-one", "1 result", 0, threshold=92, similarity=0.995)
        d.click(517, 237)  # Guides
        d.move(1100, 420)
        d.expect_text("search-guides", "docs/interrupts.txt", 2)
        d.key("shift-tab")
        d.expect_text("search-home", "first.txt", 2)
        d.key("ret")
        d.wait("document opened")
        d.expect_text("search-opened", "keyboard interrupts today")
        assert "keyboard" not in d.log().split("desktop ready", 1)[1].lower()
        print("PASS shell phrases and file type, two scopes, mouse and keyboard selection, Notes")


if __name__ == "__main__":
    workflow(sys.argv[1])
