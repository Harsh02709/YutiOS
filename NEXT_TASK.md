# Reproducing v0.1

The desktop, visual refinements and local kit were verified together
at `a901f635911d37ae7e65731f69aa9ef3b368e88e`. The
[Test results](TEST_RESULTS.md#v01-combined-check)
identify the build and [quick start](docs/QUICKSTART.txt) explains
how to check the kit and run the guest.

To reproduce a specific kit, use its source archive or check out the commit
in its `REVISION` file. Run `make setup`, `make -j4 verify` and
`make -j4 MODE=release verify`. Run `make package` from a Git checkout.
It archives the current commit. See [Build](docs/BUILD.md#local-qemu-test-kit).

## Future work

Allow a bundled job to yield to the desktop between user time slices.
Keep the normal VM offline and RAM-only by default.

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
