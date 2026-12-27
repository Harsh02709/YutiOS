# Yuti OS 0.1 • development on finals

The x86-64 modular monolithic kernel boots an interactive desktop via Limine
on QEMU. Seven built-in apps, offline search, RAM storage, IRQ-driven input,
graphics, window operations, RTC and power controls run together. The first
complete desktop workflow passed in a fresh clone. See TEST_RESULTS.md and
checkpoints/LATEST.md for tested hashes. Current dependencies are listed in
docs/BUILD.md and docs/CLOUD.md. Next priorities are kernel-managed virtual
mappings and opt-in virtual storage. User processes, networking, permanent
installation and physical hardware support are out of the tested scope.
