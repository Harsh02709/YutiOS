# Continue from 05f37d8 or later

Check for subsequent work on finals first. Extend the verified ring 3
boot check in arch/x86_64/probe.c and memory/paging.c with one trusted,
embedded freestanding ELF64 program launchable through Terminal.
Validate one RX segment and the entry, preserve NX and supervisor bits,
bound execution and output and release every temporary frame. Reject
other inputs. No binaries from Home. Run make setup, make -j4 verify
and make -j4 MODE=release verify. Check the guest output, repeated
launch, both firmware paths and all existing kernel faults.
