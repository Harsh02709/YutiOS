# Learn Yuti by changing one behavior at a time

For a guided first pass, open [Inside Yuti OS](Yuti-OS-Study-Guide.pdf).
For hands-on work start with [Build](BUILD.md) or [rootless Debian setup](CLOUD.md).
Run `make test` for a baseline and open [the component map](COMPONENT_MAP.md).
Use disposable QEMU images. Keep experiments local until the original
tests and your added checks pass.

| Work through | Exercise | Evidence to collect |
|---|---|---|
| [Boot and memory](ARCHITECTURE.md) | Locate the first page of the backbuffer and predict the two adjacent fault addresses. | Compare with `make test-exceptions` and explain the NX error. |
| [Input and rendering](ALGORITHMS.md) | Follow one mouse packet through the queue. Vary the pitch in the host graphics test. | Explain the Y axis conversion and verify that padding stays intact. |
| [The note walkthrough](CODE_WALKTHROUGH.md) | Change a note in Terminal while Notes has unsaved edits. | Confirm the editor asks before replacing the other version. |
| [Storage](STORAGE.md) | In the host fixture, choose a failure just before the last header write. | Show which slot restores and why the old copy survives. |
| [Search and arithmetic](ALGORITHMS.md) | Compare an unquoted prefix query with the same text in quotes. Try a chain of rounded divisions. | Add host assertions for the results and explain the differences. |
| [The desktop](DEMO.md) | Minimize a dirty note and request a close in Task Manager. | Confirm the prompt comes to the front and Cancel keeps the edits. |

End with `make verify` and the [interview questions](INTERVIEW_GUIDE.md).
Compare cooperative kernel workers with the two timer-preempted tasks
in `run duet`. Use `make test-privilege` to trace the private address
spaces and `make test-pipe` to examine blocked system calls and cleanup.
The desktop still waits for the user programs to return.
