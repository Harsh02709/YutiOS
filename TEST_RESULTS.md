# Verification log

Initial checkout matched remote main at e0770fb. Git integrity check passed.
Initial finals creation verified by git ls-remote. No OS tests run at this point.

## 2c49778 • first boot

- make setup, make -j4 iso and make test passed. Five host suites include
  20,000 seeded heap operations, frame exhaustion, formatting, input overflow,
  RAM file mutations, search, shell and calculator edge cases.
- readelf -lW showed four LOAD segments RW, RX, R, RW, no interpreter or
  unresolved symbols. QEMU 10.0.13 TCG pc 256 MiB, no NIC, SeaBIOS and
  OVMF_CODE_4M.fd both reported memory ready (65068 and 63458 free pages),
  framebuffer 1280x720x32 pitch 5120, keyboard ready, wheel mouse, PIT 100 Hz
  and "timer live, kernel ready". No actual application tests yet.
