# Yuti OS component map

The kernel and all eight applications link into one ELF64 image. Read
the headers for ownership and calling conventions before changing an API.

| Task | Start here | Verify with |
|---|---|---|
| Build assets, boot CD and kernel | [Makefile](../Makefile), [scripts](../scripts), [Limine settings](../boot/limine.conf) | `make setup`, `make iso` |
| Trace the handoff to C | [Linker script](../arch/x86_64/linker.ld), [entry](../arch/x86_64/entry.asm), [kernel_main](../kernel/main.c) | `make test-boot` |
| Run bundled ELF programs | [Hello](../user/hello.c), [Word count](../user/wc.c), [Duet](../user/duet.c), [Producer](../user/fold.c), [Pipe](../kernel/pipe.c), [Consumer](../user/letters.c), [Runtime](../user/runtime.h), [ELF reader](../kernel/elf.c), [launch and return](../arch/x86_64/program.c) | `make test-unit`, `make test-privilege`, `make test-uefi` |
| Rebuild the local kit | [Package script](../scripts/package.py), [ISO staging](../scripts/iso.sh) | `make package` |
| Diagnose faults or power control | [Entry stubs](../arch/x86_64/vectors.asm), [platform](../arch/x86_64/platform.c) | `make test-exceptions`, `make test-uefi` |
| Manage RAM and mappings | [Allocator](../memory/allocator.c), [paging](../memory/paging.c) | [Host memory tests](../tests/unit/memory.c), guest guard faults |
| Decode and deliver input | [PS/2](../drivers/input/ps2.c), [decoder](../drivers/input/decode.c), [events](../include/yuti/platform.h) | [Host input tests](../tests/unit/input.c), `make test-integration` |
| Draw windows and route events | [Renderer](../graphics/render.c), [window manager](../desktop/windows.c), [panels](../desktop/panels.c) | `make test-graphics` |
| Composite and place windows | [Compositor](../desktop/compositor.c), [snap](../desktop/snap.c) | `make test-snap`, `make test-unit` |
| Switch or restore windows | [Alt+Tab overlay](../desktop/switcher.c), [input routing](../desktop/windows.c) | `make test-tasks` |
| Draw and save images | [Paint](../apps/paint/paint.c), [shared image scaler](../graphics/image.c) | `make test-paint` |
| Inspect apps or close one | [System](../apps/system/system.c), [Task Manager](../apps/system/tasks.c) | `make test-tasks` |
| Measure display and input activity | [Sampler](../desktop/activity.h), [graphs](../apps/system/activity.c) | `make test-unit`, `make test-tasks` |
| Move text between apps | [Clipboard](../desktop/clipboard.c), [Notes](../apps/notes/notes.c), [Calculator](../apps/calculator/ui.c) | `make test-clipboard` |
| Parse commands and expressions | [Terminal](../apps/terminal/terminal.c), [expression evaluator](../apps/calculator/eval.c) | `make test-unit`, `make test-calculator` |
| Work with files | [Explorer](../apps/explorer/explorer.c), [RAM API](../include/yuti/fs.h), [RAM implementation](../filesystem/ramfs.c) | [Files and editor tests](../tests/unit/files.c) |
| Save and restore Home | [IDE](../drivers/storage/ide.c), [slot manager](../filesystem/home.c), [codec](../filesystem/snapshot.c) | `make test-storage` |
| Save and load Settings presets | [Preferences](../apps/system/preferences.c), [Settings](../apps/system/system.c) | `make test-unit`, `make test-storage` |
| Search by phrase or prefix | [Index and ranking](../filesystem/search.c), [search UI](../apps/search/search.c), [preview](../apps/search/preview.c) | `make test-search` |

All test commands run from the repository root. See [Build](BUILD.md)
and [Testing](TESTING.md) for host dependencies and expected evidence.
