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

The [desktop checks](../ACCEPTANCE.md) 1–26 were exercised across these runs. QMP mouse launched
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

## aeb86e3 • explicit Home snapshots

Reproduced the 85d4b83 baseline with setup, ISO, seven host suites, BIOS,
OVMF, five fault cases and the desktop workflow. Built debug and release
ISOs with storage. Nine host suites passed, including 24 interruption points
with both failed and partial-write variants, failed first save, read errors,
metadata corruption, maximum files and malformed record streams.

The debug BIOS and OVMF RAM-only boot checks, desktop workflow and all five
fault tests passed. Debug and release QEMU storage runs created a folder
and note, saved through the new panel, rebooted, reopened through Search,
made another snapshot from Terminal and reopened again. The test changed
the newest copy and recovered the older one. Both damaged copies and
wrong model, capacity or serial prevented writes. The release run also
cross-checked both CRCs using Python zlib and refused a newer disk version.
The host launcher rejected links, a FIFO and wrong-size files.

Inspected actual captures of Files, the storage panel before and after a
save, and the recovered note. The green-channel matcher initially missed
the amber snapshot label. Selecting red for that label passed on rerun.
A separate OVMF shutdown check found the fixed BIOS power port was wrong
under UEFI. Boot remained functional.

## Session 03 • power, clipboard, search and application control

- At 990eabe the same QEMU PC powered off cleanly through 0x604 under
  SeaBIOS and 0xb004 under OVMF. Both checks observed process exit.
- At db0553d a selection from Notes reached Terminal and Search. Pasting
  into a command preserved the suffix and required Enter. A Calculator
  result reached Notes. Multiline input was rejected in the shell and
  guest reset cleared the text selection. Inspected the Calculator and
  Search captures.
- At 5856221 exact quotes excluded a file with an intervening word.
  The two all-location results became one in Home and one in Guides.
  Verified clicks, Tab, Shift+Tab, shell phrases, highlighting and
  reopening in Notes. The initial count matcher missed muted text and
  a relaxed matcher accepted a transient zero. A stricter similarity
  check rejected the zero frame. Inspected both corrected result screens.
- A clean archive of 5856221 with the cached toolchain passed setup,
  debug ISO linking and eleven host suites. The launcher created and
  reused a dedicated image in two boots. The image stayed byte-for-byte
  blank without an explicit save. Clipboard, search, snapshot and storage
  host suites also passed with GCC AddressSanitizer and UndefinedBehaviorSanitizer.
- At effbc79 Task Manager restored minimized Notes. A close request for
  the minimized dirty note brought its prompt forward. Cancel preserved
  the typed text. A separate close removed Terminal. Inspected both the
  application list and the discard prompt. The memory bar uses global
  page counts, with no attribution of memory to individual processes.

### Final implementation effbc790b7fc9afd72dd413c0f20395c570a7a41

A fresh archive of this commit reused the verified .deps toolchain.
`make setup` and `make -j4 verify` passed from that clean debug tree.
`make -j4 MODE=release verify` passed in the working checkout. Each run
included 11 host suites, BIOS boot, OVMF boot and shutdown, five fault
guests, desktop workflow, clipboard, search, task controls and the full
storage suite. All guests used QEMU TCG without a network card. Snapshot
save, restart, corruption and recovery tests used SeaBIOS.

The optimized ELF had four LOAD segments (RW, RX, R, RW), no interpreter
and no unresolved symbols. xorriso reported both BIOS and UEFI entries
for the ISO. SHA-256 for the tested release ISO was
`3828d5f6e5075b99ce2279d107b04fc32de8eeecb7f8c9bb7438a0f1f0c3cf72`.
Rebuilt ISO timestamps can change this digest.

## df7600b • Clock and Calendar

Recovered finals at e8c66e1 and passed make setup and make -j4 verify
before extending it. At df7600b the debug ISO and all twelve host suites,
test-integration, test-clock and test-resolutions passed. Checked actual
QEMU calendar, stopwatch and timer captures including 800x600. The mouse
initially obscured the Open note label in the matcher, so the test moves
the pointer away before checking text. The QEMU clock fixture uses the
leap day 29 February 2024. The 1366-wide mode remains host-only (DISP-01).

## Session 05 • 058622b

A local verify run picked up unfinished Paint sources during a recursive
Make invocation. Retested e989761 in an isolated git archive with the same
tools. The full debug baseline passed. A separate staged scheduler build
passed make test, test-tasks, test-clock and test-exceptions. The first
stack test used the wrong Python variable. After correcting the ISO
argument, all six injected faults passed including a write into Clock's
lower guard (vector 14, error 2). Inspected the live worker table. The
clock test exercised a hidden and an open countdown in both display modes.
The host test runs the same NASM switch, with a fake tick source for wrap.

## Session 06 • 3df77da and 0b28a41

Reproduced the incoming 3df77da debug suite in a clean git archive with
cached tools. All 15 host suites and the complete debug verify target
passed, including the previously undocumented snap and Paint workflows.

At 0b28a41 the debug ISO, all host suites and test-tasks, test-integration,
test-snap and test-paint passed. The release ISO booted on SeaBIOS and
OVMF and shut down through the OVMF power port. No undefined symbols.
QEMU tests used the offline PC with TCG and 256 MiB RAM. Inspected the
Paint and Properties captures, two snapped windows and compact eraser.
A covered Terminal returned pixel-for-pixel unchanged. The repeated
Delete left seven windows open. A repeated Enter left the overwrite
prompt visible and the restored drawing intact.

On this x86-64 cloud host the graphics test (cc -O2) measured 53.301 ms
of process CPU time for one reference draw and 2.972 ms for the same
optimized draw at 1280×720. The scene uses the real renderer, cached
wallpaper and deterministic test windows with the front one maximized.
It invoked eight window draws before and one after. The timer excludes
presentation. This single sample does not measure VM frame rate. All
compared pixels matched, including 100 seeded partial redraws.

## Session 07 • 14d4919 through 05f37d8

Reproduced the incoming 14d4919 debug verify target from a clean archive.
Preserved previous workspace drafts outside the checkout and kept the
newer shared compositor, Files and Paint work. At 8f83f2a all host tests,
the six guest kernel faults, Task Manager and both Clock sizes passed.
A separate simulated PIT and CMOS run observed ten Clock activations
after startup over 1,000 idle ticks, including a tick wrap.

At eae1489 and b5721b8 the updated host suites, BIOS boot, scientific
calculator and viewer workflows passed. Inspected compact Calculator,
angle history and zoomed Paint captures. The optional sweep from a3c369b
matched 37,908 finite results and 183 rejections with mpmath.

A separate clean archive at b5721b8 passed the complete release verify target.
At 05f37d8 both builds booted in SeaBIOS and OVMF and passed the
GDB CPL and CR3 check. The host mapping test passed. All six intentional
debug kernel faults still reached their expected panic paths. The new
boot tests execute a trusted probe only. See docs/ARCHITECTURE.md.

## Session 08 • embedded program and reproducible builds

The working tree on GitHub had advanced through c87c86e (ELF launch),
6c3cb40 (splash and reproducible ISO) and 82d78c9 (local kit and a
synchronized Terminal capture). The previous handoff ended at 05f37d8.
The Cloud shell failed to reconnect with HTTP 502. All results here come
from fresh GitHub Actions checkouts on Ubuntu 24.04, using the repository's
offline single-CPU QEMU configuration. No prior workspace drafts were applied.

- [0ba8737](https://github.com/Harsh02709/YutiOS/actions/runs/52164235755)
  added the workflow. Both incoming debug and release suites passed,
  including the splash assertions, privilege transitions, three BIOS
  launches, unknown program refusal and the six intentional kernel faults.
- [3d07e7f](https://github.com/Harsh02709/YutiOS/actions/runs/52164361495)
  passed setup and both complete verify targets. The host loader accepted
  the actual embedded ELF and rejected its truncated payload. OVMF reached
  desktop, launched hello, showed the expected ring 3 output, recovered
  frames and shut down. Both modes exercised RAM and optional Home storage,
  GUI input, rendering and the eight applications.
- The 3d07e7f release runner additionally built two matching release ISOs,
  repeated the boot, UEFI, splash and privilege checks and verified the ISO,
  source and revision checksums. ISO SHA-256 on that runner was
  `268eaa76ba8aac32cab3fb47a8df20cbcf7e2434e7b2812e5cd87b116dbb4414`.
  The kit was temporary and stayed on the runner.

## Session 09 • restored verification on finals

The Cloud executor could not recover its previous session. The results
below are from the repository's GitHub Actions jobs on Ubuntu 24.04.
The previous local draft predates the current Paint format and was
excluded. The recorded handoff at 6fc97e1 was already superseded.

- [6329bef](https://github.com/Harsh02709/YutiOS/actions/runs/52165415813)
  passed both jobs. Inspected the 800×600 alarm selection at 23:59 on
  leap day and the latched state after midnight on March 1.
- [70ea75b](https://github.com/Harsh02709/YutiOS/actions/runs/52165895275)
  reached Paint in both builds. The saved drawing was present, but a
  stale relative pointer missed the type button after reboot. The failing
  capture showed Text and zero results.
- [f759b1d](https://github.com/Harsh02709/YutiOS/actions/runs/52171061771)
  passed both full verify runs and the release kit. Inspected the same
  capture with Paint selected and one drawing, plus the raised dock and
  the three-match Notes replacement dialog.
- [936c7d1](https://github.com/Harsh02709/YutiOS/actions/runs/52171231028)
  passed both full suites and packaging. The host suite opened a renamed
  image, refused to substitute an image for an existing text file and
  exercised suffix fallback. Each guest checked 3,840 cell colors on
  disk and after reboot. Release ISO on that runner had SHA-256
  `b12692a2f9fbef66d504526754ed4eda55e410dbcd41d651f32751405817bac8`.
- [14e2588](https://github.com/Harsh02709/YutiOS/actions/runs/52171489510)
  failed compilation in both modes on an undeclared NULL in eval.c.
  b4eaaca added the required standard header.
- [b4eaaca](https://github.com/Harsh02709/YutiOS/actions/runs/52171589435)
  passed both full suites and the release kit. Inspected the small
  Programmer keypad, 8-bit and 32-bit conversions and History listing
  both 8-bit and 16-bit expressions. The two sizes exercised width
  recall, copying into Notes and a shift whose result depends on width.
  The release runner reported ISO SHA-256
  `c224f427506fe1007d26d6d4364c4a7a917563cf8d0acf2fb3f837d3c1f7fe66`.
- [c4f3734](https://github.com/Harsh02709/YutiOS/actions/runs/52171820881)
  passed both modes and packaging. Inspected the highlighted guide, a
  restored Paint preview and Search snapped on an 800×600 display.
- [61e3694](https://github.com/Harsh02709/YutiOS/actions/runs/52172243277)
  passed both modes and packaging after binding repeated key makes to
  the original focus. Notes closed cleanly after repeated Enter. Back
  checks were scoped to result rows outside the preview heading.
- [98b43ba](https://github.com/Harsh02709/YutiOS/actions/runs/52172370465)
  passed both modes and the kit. The host checked both embedded ELF files
  and truncated segments. SeaBIOS exercised seven successful launches.
  Missing and directory inputs were refused. The full-size Notes file
  produced 2,047 LF, 2,048 words and 4,095 bytes. OVMF ran hello, counted
  the memory guide, then ran hello again before shutdown. Frame recovery
  and the empty input check in hello passed. Runner ISO SHA-256
  `84f916ee47a3c62f947ef1bd7274d50ef5c7d7d027df7118707a3be070702e02`.
- [7c899c7](https://github.com/Harsh02709/YutiOS/actions/runs/52172660592)
  failed a new guest spelling test. Home already contained a note with
  the requested word, so expecting no suggestion was incorrect. dbe5693
  uses a word initially present only in a guide.

## Session 10 • recovery through a2bb95e

Inspected GitHub Actions runs [52172929755](https://github.com/Harsh02709/YutiOS/actions/runs/52172929755),
[52173030958](https://github.com/Harsh02709/YutiOS/actions/runs/52173030958)
and [52215912159](https://github.com/Harsh02709/YutiOS/actions/runs/52215912159).
Both debug and release succeeded in each. A clean local archive of
a2bb95e also passed setup and the complete debug verify target. It
covered suggestions, switching, Activity, presets, folder scope and
the new duet program. OVMF recorded eight PIT switches and four slices
per task. GDB observed A/B/A/B roots in user mode and the original
desktop root after return.

## Session 10 • 0cdebd5

The new input host test passed after the release recovery changes.
Targeted development runs passed the host suites, BIOS boot, OVMF
shutdown, privilege and keyboard workflows. Boot released the blocked
reader after a producer timeout. Both firmware tests checked letters.
BIOS also checked refusal of invalid paths, a 4,095-byte file twice,
empty input, resumed duet and a later hello. At both 800×600 and
1280×720 the new Settings controls, scope of Notes statistics, undo and
a dirty close passed. Inspected the real palette and statistics captures.

The first build rejected a nested initializer. The first host UI fixture
left Notes active before an older Files workflow. Both were fixed.
The initial QMP test assumed three typed characters were one undo unit.
The capture showed the final character had been undone. The corrected
test performs three undos and verifies the restored text.

## Session 10 • final checks

- A clean archive of 0cdebd5 passed `make setup` and `make -j4 verify`
  in debug mode. In a separate release archive all tests through Paint
  passed. The Calculator suite passed at 1280×720, then the host received
  an unexpected QMP greeting starting the 800×600 guest. That first
  message was not logged. The unchanged release Calculator and keyboard
  targets passed on rerun at both sizes. Both complete CI jobs on
  [15d1791](https://github.com/Harsh02709/YutiOS/actions/runs/52222249243)
  passed, including release packaging.
- At 93fa42c, `make test-pipe` passed in debug and release with SeaBIOS
  and OVMF. The test-only guest checked early reader exit, one blocked
  send, frame recovery and a fresh channel. Both production ISOs compared
  byte for byte with the corresponding 0cdebd5 builds.
- `make package` at 93fa42c built two matching release ISOs, passed the
  firmware, splash and privilege tests and verified all three checksums.
  The local ISO has BIOS and UEFI boot entries and SHA-256
  `b98f093defdb7ca8d17ca9a68ea5a34699913fceb61fb3d4de86f3564e08aa9f`.
- f0efce3 retains the offending QMP reply in the error. Two simulated
  invalid replies were rejected before capability negotiation. Real
  boot and pipe tests passed in both modes and release Calculator passed
  again. The unexpected greeting did not recur in 280 local connection
  checks. Its cause remains unknown.

## v0.1 combined check

Final source revision `a901f635911d37ae7e65731f69aa9ef3b368e88e` includes
the desktop changes in 141b374, recording and presentation in 4eb9dd8
and the firmware and wallpaper test fixes in ecbc9fc and a901f63.
[The combined run](https://github.com/Harsh02709/YutiOS/actions/runs/52255642265)
exercises debug and release on separate Ubuntu 24.04 runners.
Each mode built its ISO and ran 21 host executables and 17 guest test
targets. Release also passed `make package`, including the fourth
checksum for QUICKSTART.txt.

| [Desktop checks](../ACCEPTANCE.md) | Evidence at this revision |
|---|---|
| 1–3 | Fresh checkouts, pinned Limine, host build and ISO generation |
| 4–7 | SeaBIOS, OVMF, serial initialization and GDB splash capture |
| 8–14 | QMP pointer and keyboard, Terminal commands, Calculator and a new folder |
| 15–20 | Notes replace, undo, redo, save, live indexing and reopening draft/entry.txt through Search |
| 21–26 | Move, resize, Alt+Tab, minimize, restore, maximize, close, System, reboot and clean shutdown |

Both jobs also tested the three sketch finishes, clipped Terminal input,
Search selection, two Home reboots, four guest resolutions, controlled
faults and the separate early reader exit image. No hardware boot or
arbitrary program loading was tested.

### Local kit and tour

On Debian 13 with GCC 14.2.0 and QEMU 10.0.13 TCG, `make package`
produced two matching release images from separate extractions. Both
matched the working release build. The kit image passed SeaBIOS, OVMF,
splash and GDB privilege checks. xorriso reported both El Torito entries.
All four checksums passed before and after ZIP extraction. The source
archive recorded the tested Git revision. The contents and executable
bits of all 187 files matched the Git tree.

| SHA-256 | File and environment |
|---|---|
| `04869905eec1900e2a46ff163b53b89e1c6fd50749ede2c1e713fdad225f0855` | Local Debian ISO |
| `1eeaa73cfd9c9285b88c455ac663a534c86020c91eeb53e98563ae3bd6992596` | Ubuntu CI ISO |
| `dbe0a472f37d29f2d4ab173808f9a04df2e25de1dbefe7f178fa28e976cdbbc0` | Source archive on both hosts |

Repeatability applies within each toolchain. Use the SHA256SUMS file
inside the kit being checked. Nothing was uploaded as a public release.

The [recorder](../../tests/record.py) used a byte-identical release ISO in a
separate capture directory. FFmpeg decoded the complete 28-second H.264
file without errors. It contains 336 frames at 1280×720 and 12 fps.
Inspected the splash, launcher, Terminal beside Calculator, Notes
statistics, Search, Paint and the Midnight wallpaper. System showed
238,212 of 245,708 KiB free and four open windows in one release
capture. These are live sample values.

Booted the ISO extracted from the delivery ZIP with networking disabled
and no Home disk. Following [QUICKSTART.txt](../QUICKSTART.txt) via
QMP, Terminal and Notes both reported 14 letters, 10 distinct and a
top count of two for e in `winter solstice`. Alt+3 found sky.txt by its
contents. The Activity capture showed input interrupts after moving
the mouse. Terminal shutdown exited QEMU with status zero.

### Local test timing

At 4eb9dd8, the first local debug run hit the 30-second GDB timeout
during the general protection test alongside other VMs. The serial log
had reached scheduler initialization. Repeating `make test-exceptions`
on the same debug ISO passed all six checks, including vector 13 with
error 0x8000. The optimized guest passed all six on the first run.

The release clipboard test passed its application transfers, then
expired before a second kernel entry following QMP `system_reset`. It
had used the 15-second desktop deadline for firmware as well. ecbc9fc
shares the 45-second kernel-entry wait with normal guest reboots,
keeps a separate 15-second desktop deadline and resets the test pointer.
Initial GDB batches that include firmware now have 60 seconds. The
guest code, exception assertions and clipboard checks are unchanged.
The local clipboard tests then passed in both modes, including the
second boot and cleared clipboard. Host checks also exercised two
successive reboot counts and propagation of a missing kernel marker.

Both modes passed on GitHub Actions at
[4eb9dd8](https://github.com/Harsh02709/YutiOS/actions/runs/52226564121)
and [ecbc9fc](https://github.com/Harsh02709/YutiOS/actions/runs/52254740439).
The local debug storage test twice captured the wallpaper picker before
Preferences returned. The two pages share a Save preset button. Replaying
the actual frames showed why waiting for that label could accept the
previous screen. The a901f63 test waits for Dock motion and then checks
the same dark pixel, restored image region, preset bytes and both CRCs.
With that fix, the debug storage suite and release save-and-reboot
test passed locally. Each guest restored both generations and reopened
the expected note through Search. The debug suite also recovered from
one damaged slot and refused to write with both slots damaged.
The complete two-mode runs above are CI results. Local runs covered
the affected targets, the desktop and the delivered kit.

## Source annotations and study guide

The reference release on main before the comments was
[c38ab8c](https://github.com/Harsh02709/YutiOS/commit/c38ab8c2a08eba12aeffdce4adb37da7db3f6e88).
On the Debian host, the annotated checkout passed the host unit tests,
release BIOS boot and release desktop integration including Search, editing,
a guest restart and shutdown. The local release ISO matched the earlier
tour image byte for byte (SHA-256
`04869905eec1900e2a46ff163b53b89e1c6fd50749ede2c1e713fdad225f0855`).
The recording shows that same guest. Build hashes can vary with the host
toolchain. See the [main workflow](https://github.com/Harsh02709/YutiOS/actions/workflows/verify.yml?query=branch%3Amain)
for results by commit.

The [guide](../Yuti-OS-Study-Guide.pdf) has a rounding exercise on page 16.
A temporary copy of the calculator test with the two extra assertions
passed against the production evaluator. The exercise is left for the
reader in the normal checkout.
