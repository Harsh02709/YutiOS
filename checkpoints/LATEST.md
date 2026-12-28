# Yuti OS v0.1 verification • 2026-12-28

The original desktop and local kit were tested at
`a901f635911d37ae7e65731f69aa9ef3b368e88e`. The desktop polish
from `141b374` and recording from `4eb9dd8` are included. The final
guest checks account for firmware time on resets and GDB boots, and
wait for Preferences before sampling a wallpaper change. The local
production ISO is byte-identical to the 4eb9dd8 build.
The completion commit changes documentation only.

Both [verification jobs](https://github.com/Harsh02709/YutiOS/actions/runs/52255642265)
passed, including the [desktop workflow](../docs/ACCEPTANCE.md). Local checks covered SeaBIOS,
OVMF, the graphical splash, ring 3 execution, the desktop tour and the
kit boot instructions. Two independent local builds matched the release
ISO. Its SHA-256 on Debian 13 was
`04869905eec1900e2a46ff163b53b89e1c6fd50749ede2c1e713fdad225f0855`.
The [test record](../docs/records/TEST_RESULTS.md#v01-combined-check) distinguishes
the CI build and documents timing fixes in the local test harness.

Use [QUICKSTART.txt](../docs/QUICKSTART.txt) for the packaged guest and
[DEMO.md](../docs/DEMO.md#record-a-guest-tour) to record the tour. The
kit is unsigned and local. The guest is offline and RAM-only by default.
Desktop apps share kernel privilege and wait for bundled jobs. Exact
1366×768 output remains firmware-dependent. See [limits](../KNOWN_BUGS.md).

The `REVISION` file identifies the exact source in each kit. See
[reproduction instructions and future work](../docs/records/NEXT_TASK.md).

## Earlier evidence

### Yuti OS 0.1 • session 10 • finals • 2026-12-28T04:21:03Z

Test harness and latest boot checks
f0efce3ae28f6bb15da474c436a5beaaaebf700e.
Verified local QEMU kit and isolated pipe test
93fa42c73d3f0b9427ab7647b0270fd6da690ee6.
Both GitHub verify jobs passed on
15d1791488c1d816b71bae3237fcba31c07f4063.

Recovered 36 newer commits after 14d4919. At that checkpoint the production code
was 0cdebd5831502e6780dc02014fa1604bae63bf1b. New work includes blocking
pipes, Notes statistics, keyboard controls in Settings and lost input
release recovery. Both normal ISOs were unchanged by the extra tests.
See [the results](../docs/records/TEST_RESULTS.md) for local verification, the QMP failure and reruns.
All 26 desktop steps are covered. Desktop apps still run in the kernel
and wait on bundled jobs.
