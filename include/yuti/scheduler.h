#ifndef YUTI_SCHEDULER_H
#define YUTI_SCHEDULER_H
#include <stddef.h>
#include <stdint.h>

#define WORKER_LIMIT 8
struct worker_info {
    unsigned id;
    const char *name;
    const char *state;
    uint64_t switches;
};

/* One CPU, kernel threads only. Yield at an ordinary C call boundary with
 * interrupts enabled, never from an interrupt handler or a critical section.
 * Slot zero is the permanent desktop. Other stacks are reclaimed on return. */
void scheduler_init(void);
unsigned worker_start(const char *name, void (*fn)(void *), void *arg);
void worker_yield(void);
void worker_sleep(uint64_t delay);
size_t worker_list(struct worker_info out[WORKER_LIMIT]);
#endif
