# Explore Yuti OS

Start with the **[illustrated study guide](Yuti-OS-Study-Guide.pdf)**.
It follows one file from the keyboard to the display, through a pair of
user programs and onto an optional disk. The links below go deeper.

## Run the system

- [Quick start](QUICKSTART.txt) covers a ready-made ISO. [Build](BUILD.md)
  and [Debian cloud setup](CLOUD.md) show how to make your own.
- [Desktop tour](DEMO.md) includes keyboard shortcuts and a recording recipe.
  [Watch the recorded guest](https://raw.githubusercontent.com/Harsh02709/YutiOS/main/docs/Yuti-OS-Tour.mp4)
  to see the same workflow in QEMU.
- [Home snapshots](STORAGE.md) shows exactly which files survive a restart.

## Read the source

| Question | Read | Try |
|---|---|---|
| How does the kernel reach C? | [Architecture](ARCHITECTURE.md) | Find the serial messages in [kernel_main](../kernel/main.c). |
| Where does each feature live? | [Component map](COMPONENT_MAP.md) | Pick one app and find its host or VM test. |
| How does Search see a new note? | [Code walkthrough](CODE_WALKTHROUGH.md) | Save a new word, search for it, then rename the file. |
| How much work does each operation do? | [Algorithms](ALGORITHMS.md) | Calculate the storage cost of the index. |
| Who owns these pointers? | [Interfaces](INTERFACES.md) | Find the lifetime of a search hit in [fs.h](../include/yuti/fs.h). |
| Which programs are isolated? | [Security boundaries](SECURITY.md) | Compare the desktop with the five embedded programs. |
| Why these trade-offs? | [Design decisions](DECISIONS.md) | Explain the case for a bounded RAM volume. |

## Change and verify

1. Pick one [exercise](LEARNING_PATH.md) and read [Development](DEVELOPMENT.md).
2. Run a focused [test](TESTING.md) and check the [desktop workflow](ACCEPTANCE.md).
3. Compare your result with the [known limits](../KNOWN_BUGS.md). Use the
   [interview questions](INTERVIEW_GUIDE.md) to practice explaining it.

## Project records

[Feature matrix](records/FEATURE_MATRIX.md) · [Current scope](records/PROJECT_STATE.md) ·
[Roadmap](records/ROADMAP.md) · [Next systems task](records/NEXT_TASK.md) ·
[Test history](records/TEST_RESULTS.md) · [Checkpoint](../checkpoints/LATEST.md) ·
[Change log](../CHANGELOG.md)
