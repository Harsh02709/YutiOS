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
| `fs_search` | Returns borrowed matched entries. Queries are local. |

See include/yuti for lengths, types and error values. The shared kernel
calls these functions directly. No user-mode system call ABI exists.
