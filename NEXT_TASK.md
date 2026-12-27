# Next integration

Start at eaaa42b or a newer checkpoint. Run make setup, make test and
make test-integration. Preserve the offline and RAM-only defaults.

1. Extend kernel/main.c after init_memory with a private 4-level paging
   arena using page_alloc, guard pages and NX. Test actual translations,
   rejection of invalid frees, recovery of physical pages and an expected
   page fault via tests/exception.py.
2. Add an optional disposable 2 MiB QEMU IDE image, probe its model, serial
   and capacity and implement explicit Home snapshots with integrity checks.
   Test blank, wrong-device, interrupted write and restore after reboot.
   Avoid writing to any real disk. Rerun the full desktop workflow.
