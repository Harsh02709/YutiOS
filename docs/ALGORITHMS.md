# How Yuti OS 0.1 processes data

These algorithms target one CPU and a bounded RAM volume. The costs below
describe the worst-case work in the code paths.

## From an interrupt to a pixel

[Vector entry](../arch/x86_64/vectors.asm) builds a uniform interrupt
frame. [dispatch_interrupt](../arch/x86_64/platform.c) counts IRQs and calls
`ps2_interrupt` for keyboard and mouse. The [PS/2 driver](../drivers/input/ps2.c)
drains at most 32 bytes per call, using the controller's AUX flag to route
each byte. The [decoder](../drivers/input/decode.c) tracks key transitions,
modifiers and repeats. Mouse packets occupy three bytes, or four with a
wheel. The header supplies the ninth sign bit for each axis. The decoder
reverses Y to match screen coordinates.

The 128-event ring writes at `(head + count) % INPUT_CAPACITY`. A full ring
drops the oldest event and increments a counter. Enqueue and dequeue each
take O(1) time. `input_poll` masks interrupts during removal. The single CPU
makes that sufficient here. A long synchronous save can still delay the
consumer enough to lose input.

The [desktop](../desktop/windows.c) draws windows back to front and tests
pointer hits front to back. Both traverse at most W visible windows. A drag
retains its target across window boundaries. The [renderer](../graphics/render.c)
clips drawing to rectangles. `present` copies or repacks A visible pixels in
O(A) time. The source row starts at pixel `y * width`, while the device row
starts at byte `y * pitch`. Pitch can include padding.

## Three kinds of memory allocation

| Operation | How it works | Cost and limitation |
|---|---|---|
| `page_alloc(n)` | Scan from each region's first free frame. Mark an ownership byte followed by tail markers. | Up to O(F) for F frames. A fragmented map can lack a contiguous run. |
| `kmalloc(bytes)` | Find the first fitting heap block. Align to 16 bytes and split if a header and usable remainder fit. | Up to O(B) for B blocks, plus frame allocation for a new arena. |
| `vm_alloc(n)` | Search the leaf table for n + 2 absent pages. Map the middle n to separately allocated, zeroed frames. | Scan up to 32,768 entries, then allocate and clear n frames. The two guard pages stay absent. |

The [physical allocator](../memory/allocator.c) stores metadata inside each
usable region. `page_free` checks owner, start and exact length. `kfree`
finds the exact payload, merges adjacent free blocks and returns empty
arenas. `memory_check` validates ownership, counters and block layout.

[Paging](../memory/paging.c) allocates 66 permanent table frames beneath
an unused PML4 entry. The 64 leaf tables each map 512 pages of 4 KiB,
giving a 128 MiB arena. `vm_translate` indexes these leaves directly in
O(1). `vm_free` requires a marked run start, clears each entry and issues
`invlpg` before releasing its frame. The higher-half direct map still
aliases these frames. Guards catch accesses across page boundaries through
the guarded mapping. They cannot detect an overrun into last-page padding.

## Saving Home and rebuilding the index

[RAM files](../filesystem/ramfs.c) occupy 64 fixed slots shared by guides,
directories and user files. `resolve` traverses components and searches
the slot array by canonical path. Each lookup scans at most 64 paths.
`fs_move` checks cycles and resulting path lengths before rewriting a
subtree. It removes old search postings before changing each path, then
reinserts the entry. A move into or out of Home marks Home as changed.

[Snapshot encoding](../filesystem/snapshot.c) walks Home breadth first.
A parent number always refers to an earlier directory, with zero reserved
for Home. This prevents cycles on restore. For N entries, S RAM slots and
P payload bytes, encoding costs O(N × S + P) because each directory listing
scans the slots. The queue holds at most S pointers. Validation checks names,
lengths, parents and duplicate siblings before applying any changes. Pairwise
duplicate checks are quadratic in N with names bounded to 63 bytes.

[home_save](../filesystem/home.c) alternates slots on the optional QEMU
disk. For a payload spanning K sectors, a successful commit writes K + 2
sectors, flushes three times and reads back K + 1 sectors. The old committed
slot remains untouched. Startup tries the newest eligible copy first and
uses the RAM API to rebuild files and postings. See [Home snapshots](STORAGE.md)
for the format and refusal rules.

## Finding and ranking files

[Search](../filesystem/search.c) maps each ASCII alphanumeric word in a
file's path and text to its first eight nonempty prefixes, or fewer for
short words. Each prefix updates a rolling hash and sets the file's bit
in one of 8,192 64-bit masks. The posting table occupies 64 KiB. Insertion
and removal each take linear time in path and text bytes.

For `in:home "ight sky" jour`, `fs_search` intersects the postings for
`sky` and `jour`. The quoted substring might start inside `night`, so
requiring the prefix `ight` would lose valid results. A phrase with no
known internal word boundary skips that filter. `rank_file` checks scope
and verifies every term against the original bytes, eliminating hash
collisions. Quoted substrings preserve punctuation and spacing and ignore
ASCII case.

| Best match for one term | Prefix | Whole word or quoted substring |
|---|---:|---:|
| Filename | 6 | 7 |
| Body | 3 | 4 |
| Other path match | 1 | 2 |

Scores sum across required terms. A scope alone scores each eligible file
one point. The snippet highlights the earliest body hit even when the
filename scores higher. For D bytes per candidate, each ordinary prefix
takes O(D) to verify. A literal of length L can take O(D × L). Inserting
a result into a list of capacity R takes O(R) time. Ties retain slot order.

## Evaluating an expression

[calc_eval](../apps/calculator/eval.c) accepts at most 255 bytes.
`expression` uses precedence climbing. It reads an atom, then consumes
operators meeting the minimum rank. Most binary operators raise the
minimum by one on the right. Power keeps the same rank, so `2^3^2`
evaluates to 512. Prefix minus binds below power, so `-2^2` gives −4.
Parsing visits the input in linear time with at most 32 expression levels.

Values use signed integers scaled by 1,000,000. `ratio` multiplies wide
magnitudes, adds half the divisor and divides before applying the sign.
Ties round away from zero. `power` uses O(log |exponent|) multiplications
for nonzero integer powers. `root` uses bounded binary search and a
midpoint comparison to round. Intermediate rounding matters. `1/3*3`
evaluates to 0.999999. The [calculator tests](../tests/unit/calc.c) cover
overflow, invalid shifts, nesting and division by zero.

Scientific functions use integer series with extra internal precision.
A reduced angle in the first octant bounds the sine and cosine series.
Radian reduction starts with 35 decimal places of pi because even a
small per-turn error builds up across trillions of turns. Arctangent
uses reciprocal and quarter-turn identities. Inverse sine and cosine
retain extra digits through the square root near the endpoints.
Logarithms separate a power of two from a value between one and two.
The exponential series uses wide integer terms with explicit limits.

Each public operation still returns millionths. The expression constant
`pi` is 3.141593. For example, `cos(pi/2)` can differ from zero by one
millionth. Tangent rejects exact odd multiples of 90 degrees and inputs
within one millionth of a radian of a pole.

## A filtered miss and its correction

[Search](../filesystem/search.c) intersects the same prefix postings for
the GUI and the shell. One unquoted term of 4 to 32 characters is eligible
for a hint only after full verification finds zero hits. For each permitted
filename, then each permitted text body, skip candidates whose length
differs by more than one. At the first unequal ASCII character, test the
remaining suffix after one insertion, removal, substitution or adjacent
swap. The first valid candidate wins. The implementation scans no Paint
pixel data for corrections. Quoted phrases retain their literal meaning.

For a corpus of B eligible bytes, a miss takes O(B) additional time and
constant scratch space. This favors predictable memory and simple updates
over frequency ranking. The desktop caches a single result set by query
and index revision. A mutation advances the revision before borrowed
entries can be reused. Clearing or closing Search discards the cache.
`index` counts active postings buckets on request. On x86-64 the postings
and file pointers reserve 8,192 × 8 + 64 × 8 = 66,048 bytes. This excludes
file contents, result buffers and temporary storage.

## Count a word across a privilege boundary

[wc.c](../user/wc.c) increments a word count when a non-whitespace byte
follows the start of the file or ASCII whitespace. It counts each LF
separately. A last line without LF can add words without increasing the
line counter. Time is linear in file size. Besides counters the program
uses a bounded decimal buffer. The kernel separately reserves 4,095
bytes of input and clears the used portion after the call.
