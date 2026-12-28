# Finish the shared v0.1 checkpoint

Read AGENTS.md and checkpoints/LATEST.md. The current endpoint is the
verified desktop, visual polish and a portfolio-ready local QEMU kit.
Stop after that checkpoint. No new milestone is requested.

## Deferred until a new request

Fetch and inspect the remote head and checkpoint first. The §43 desktop
workflow, both pipe endpoint exits and local package verification are
covered. Keep the normal VM offline and RAM-only by default.

Next make a bundled job yield to the desktop between user time slices.
Start with the existing duet in arch/x86_64/program.c. Separate bounded
launch, resume and cleanup. Return through the existing kernel boundary
before dispatching desktop events. Preserve the synchronous tests,
private address spaces and trusted ELF restriction. Check partial setup,
completion, timeout, faults and cancellation for leaked pages or stacks.

Extend tests/privilege.py and the QMP desktop checks. Type in another
window while the job is active, confirm its output on return, cancel a
second launch and run hello afterward. Retain the two firmware pipe tests.
Run `make setup`, `make -j4 verify`, `make -j4 MODE=release verify` and
`make package` from committed HEAD. If the QMP greeting failure recurs,
keep the full message now printed by tests/boot.py before diagnosing it.
