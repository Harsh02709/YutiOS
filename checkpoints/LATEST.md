# Yuti OS 0.1 • session 09b • finals • 2026-12-27T21:21:27Z

Implementation 9ad71487fd368ad8abd9507ccdaa900fdedab545.
Last confirmed full verification, build, boot and known working revision
98b43bae06a64660f5eb326b3573712de09504f0.

Search preview and repeat handling passed at 61e3694. At 98b43ba the
build links a second trusted ELF, user/wc.c, and user/runtime.h supplies
the common wrappers. See arch/x86_64/program.c, the two public headers,
Makefile, Terminal and the host, privilege and shutdown tests. The scalar
input call is bounded to a single selected file. No general file API.

At 98b43ba both GitHub Actions modes passed compilation, ISO, SeaBIOS,
OVMF, allocator recovery, IRQ and PS/2 input, six deliberate faults,
CPL and CR3 checks, Home, graphics and app workflows. The release kit
passed with two matching builds. Results and limitations are recorded
in TEST_RESULTS.md and KNOWN_BUGS.md. Images in docs/DEMO.md are crops
from synthetic QEMU runs at b4eaaca and c4f3734.

7c899c7, dbe5693 and 9ad7148 add one-edit suggestions, index occupancy,
a query cache and desktop/switcher.c with Alt release handling. Check
NEXT_TASK.md before treating newer code as verified. The Cloud shell
was unavailable. Use the existing offline runners or a local VM.
