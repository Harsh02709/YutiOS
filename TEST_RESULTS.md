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

## eaaa42b • desktop workflow

Fresh shallow clone of finals at eaaa42b97e921bd2595459df7381be759f6d6563,
reused verified host tools, fresh Limine checkout. make setup, make -j4 test
test-uefi test-exceptions and make test-integration passed. Seven host
executables. QEMU BIOS and UEFI reached desktop, #UD and #GP captured expected
registers, vectors and errors on two additional guests. Manual QMP screenshot
review confirmed splash and sketch at 8211c2e and desktop, Terminal, Calculator,
Files, Search, Notes, System and Settings at eaaa42b.

The §43 steps 1–26 were exercised across these runs. QMP mouse launched
Terminal, keyboard executed sysinfo, memory and calc. Calculator evaluated
2+3*4 to 14. Moved and resized Calculator, switched, minimized, restored,
maximized and closed windows. Created draft/entry.txt with sundial487,
saved in Notes, found via local search, reopened in Notes, checked System
and Settings, rebooted into the desktop then shut down. No guest NIC.
The first text assertion missed a visible folder on a selected background.
Fixed the host matcher and reran successfully. Search results can appear on
prefixes before the final character is painted. No persistence claimed here.

## 6c2641e • guarded virtual memory

Reproduced the 327b673 baseline with make setup, test, test-uefi,
test-exceptions and test-integration. Rebuilt with paging. Debug and
MODE=release passed make test, test-uefi and test-exceptions. The debug
desktop workflow passed through shutdown. An initial BIOS guest exceeded
15 seconds with many concurrent QEMU instances and no serial output.
Separate reruns passed. The existing #UD and #GP tests still pass.

At 1280x720, the lower write, upper read and NX fetch each reached the
real page fault handler. CR2 was 0xffffc00000000fff, 0xffffc00000385000
and 0xffffc00000001000. Error codes were 2, 0 and 0x11 respectively.
Each successful boot also validates HHDM aliases, rejected invalid frees,
remapping, zeroing, free page counts and memory_check().
