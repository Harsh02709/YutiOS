# Shared v0.1 checkpoint complete

The verified desktop, visual refinements and local kit are complete
at `a901f635911d37ae7e65731f69aa9ef3b368e88e`. All four developers
should stop here per [AGENTS.md](AGENTS.md). No routine follow-up
commit is needed. [Test results](TEST_RESULTS.md#v01-combined-check)
identify the build and [quick start](docs/QUICKSTART.txt) explains
how to check the kit and run the guest.

To reproduce the exact source revision, use the source archive inside
the kit or a clean checkout at the commit above. From that source run
`make setup`, `make -j4 verify`, then `make -j4 MODE=release verify`.
Run `make package` only from the Git checkout. It archives HEAD, so the
source revision will change if you rebuild from a later documentation
commit. See [Build](docs/BUILD.md#local-qemu-test-kit).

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
