# Continue native desktop integration

Fetch finals and inspect work after 0b28a41. Add the remaining scientific
functions and angle controls to apps/calculator/eval.c and ui.c. Keep
the kernel integer-only and the shell in radians. Check error boundaries,
history, inverse functions and button input in QEMU at 800x600 and
1280x720. Add timed worker notifications for Clock and test early wake,
deadline expiry and stack reuse. Keep the offline and RAM-only defaults.

Run make setup, make -j4 verify and make -j4 MODE=release verify, inspect
the captured frames and record the tested hash. See docs/CLOUD.md.
