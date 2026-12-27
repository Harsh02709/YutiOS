"""Exercise the real window table, including a veto from minimized Notes."""
import sys

from desktop import Desktop


def workflow(iso):
    with Desktop(iso, log_name="tasks.log") as d:
        d.boot()
        d.key("alt-2")
        d.key("alt-5")
        d.type("preserve487")
        d.key("alt-m")
        d.wait("minimize Notes")
        d.key("ctrl-shift-esc")
        d.wait("focus System")
        d.move(1120, 390)
        d.expect_text("tasks", "Restore", 1)
        d.click(805, 330)  # Second row, Notes
        d.wait("focus Notes", 2)
        d.expect_text("tasks-restored", "preserve487")
        d.key("alt-m")
        d.key("ctrl-shift-esc")
        d.wait("focus System", 2)
        d.key("delete")
        d.wait("focus Notes", 3)
        d.expect_text("tasks-veto", "Close without saving?", 2)
        assert "close Notes" not in d.log()
        d.key("esc")
        d.expect_text("tasks-canceled", "preserve487")
        d.key("ctrl-shift-esc")
        d.wait("focus System", 3)
        d.key("up")
        d.key("delete")
        d.wait("close Terminal")
        d.key("tab")
        d.expect_text("tasks-overview", "Free memory", 1)
        assert "preserve487" not in d.log()
        print("PASS task list, mouse restore, unsaved close veto, cancel and close")


if __name__ == "__main__":
    workflow(sys.argv[1])
