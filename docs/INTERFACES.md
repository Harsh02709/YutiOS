# Kernel interfaces

| Entry point | Contract |
|---|---|
| `page_alloc(n)` | Returns a physical run or zero. Return exactly that run to `page_free`. |
| `vm_alloc(n)` | Zeroed kernel pages between guards. Pass the original base to `vm_free`. |
| `worker_start(name, fn, arg)` | Borrows name and argument until return. The name must remain valid for readers of the worker list. Returns an ID or zero. |
| `worker_yield()` | Cooperative switch from thread context with interrupts enabled. No allocator calls from IRQs. |
| `worker_sleep(ticks)` | Worker-only wait. Zero yields. Returning from the entry function terminates the worker. |
| `worker_notify(id, bits)` | Latch flags for a live non-desktop worker. Matching bits make a waiter ready. Thread context only. |
| `worker_wait_until(mask, deadline)` | Consume matching flags or return zero at a PIT deadline within INT64_MAX ticks. A pending match wins at expiry. |
| `worker_list(out)` | Copy up to WORKER_LIMIT records into a caller-provided array. States and switch counts describe kernel threads. |
| `input_poll(out)` | Take one queued keyboard or mouse event on the desktop thread. |
| `app.event(e)` | Receives the full client bounds and a clipped drawing surface on DRAW. Covered clients can skip DRAW. KEY includes a repeat flag. Apps may veto CLOSE. |
| `fs_open(path, out)` | Returns a borrowed entry. Reopen after any mutation. |
| `fs_search` | Returns borrowed matched entries. Combine in:home or in:docs with type:text or type:paint. |
| `fs_search_hint` | Same results as fs_search plus a possible single-word correction on a miss. No edits are applied. |
| `fs_index_revision` | Reuse hit pointers only on the desktop thread and while this number matches. |
| `fs_index_stats` | Live file count, occupied buckets, bucket count and allocated bytes for the two index arrays. |
| `calc_eval_width` | Evaluate with 8, 16 or 32-bit unsigned bitwise operators. The optional forms output is empty on error or a result outside that word. |
| `image_fit`, `image_draw` | Fit a decoded 80×48 image inside a positive area and paint it using the current clip. |

See include/yuti for lengths, types and error values. The desktop calls
these functions directly.

## Bundled ELF calls

All five embedded programs share a scalar interface. The
[call numbers](../include/yuti/user.h) go in RAX and one scalar argument
goes in RDI before `int $0x80`. The return value is in RAX.

| Call | Result |
|---|---|
| USER_TICKS | Monotonic PIT tick count |
| USER_PUTCHAR | Append one printable ASCII byte. Return 1. Invalid input or exceeding 127 characters ends the run with a fault. |
| USER_READ_BYTE | RDI selects a byte of the launch input. Return 0 to 255 or UINT64_MAX for any index outside that input. |
| USER_EXIT | Zero requests successful return. Other values report failure. |
| USER_SLICES | Count of PIT interrupts charged to this task. Reading it never yields. |
| USER_SEND | Writer only. Send a byte in RDI. Return 1 on delivery to the pipe. A full pipe blocks. |
| USER_RECEIVE | Reader only. Return one byte in FIFO order. An empty pipe blocks until data or EOF. |
| Other number | UINT64_MAX |

No pointers, paths, handles or devices cross the gate. The kernel calls
`user_wc(input, length)` with up to 4,095 bytes. `user_hello()` always
gets empty input. Consume each result before another launch.
`user_letters(input, length)` gives input only to the producer. The two
pipe calls return UINT64_MAX for a missing or wrong endpoint, a send
outside the byte range, a closed reader, or EOF after the writer exits
and the buffer drains. A pipe lasts for one pair only.
