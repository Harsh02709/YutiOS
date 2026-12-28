# Continue directly on finals

Fetch and inspect the newest commit and checkpoint. The Activity view,
presets, folder search, preempted pair, keyboard controls and pipe have
landed. Verify 0cdebd5 with make setup, make -j4 verify and
make -j4 MODE=release verify in clean trees. Run make package from
committed HEAD. Check the kit hashes and record the completed results.

Next exercise a blocked writer when its reader exits early in
arch/x86_64/program.c. Verify that a full pipe resumes the writer with
the closed-end result, both address spaces are freed, and a new stream
starts empty. Extend tests/privilege.py and run both firmware checks.
Preserve the default RAM-only offline VM and trusted image restriction.
