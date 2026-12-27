#include <yuti/log.h>
#include <yuti/memory.h>
#include <yuti/paging.h>
#include <yuti/platform.h>
#include <yuti/scheduler.h>

enum state { EMPTY, READY, RUNNING, SLEEPING, FINISHED };
enum { STACK_PAGES = 8 };
struct worker {
    enum state state;
    unsigned id;
    const char *name;
    void *stack;
    uintptr_t *sp;
    void (*fn)(void *);
    void *arg;
    uint64_t since, delay, switches;
};

static struct worker workers[WORKER_LIMIT];
static unsigned current, next_id = 1;
extern void context_switch(uintptr_t **old_sp, uintptr_t *new_sp);
extern void worker_entry(void);
extern bool check_context(void);

size_t worker_list(struct worker_info out[WORKER_LIMIT]) {
    static const char *const names[] = {"empty", "ready", "running", "sleeping", "finished"};
    size_t n = 0;
    for (unsigned i = 0; i < WORKER_LIMIT; i++) {
        struct worker *w = &workers[i];
        if (w->state != EMPTY && w->state != FINISHED)
            out[n++] = (struct worker_info){w->id,w->name,names[w->state],w->switches};
    }
    return n;
}

unsigned worker_start(const char *name, void (*fn)(void *), void *arg) {
    if (!name || !*name || !fn || !next_id || !workers[0].id) return 0;
    unsigned i = 1;
    while (i < WORKER_LIMIT && workers[i].state != EMPTY) ++i;
    if (i == WORKER_LIMIT) return 0;
    void *base = vm_alloc(STACK_PAGES);
    if (!base) return 0;
    /* Zeroed slots for r15..rbp followed by a synthetic return address. */
    uintptr_t *sp = (uintptr_t *)((uintptr_t)base + STACK_PAGES * PAGE_SIZE) - 7;
    sp[6] = (uintptr_t)worker_entry;
    workers[i] = (struct worker){
        .state=READY, .id=next_id++, .name=name, .stack=base, .sp=sp, .fn=fn, .arg=arg
    };
    return workers[i].id;
}

/* Run only after leaving a finished stack. Both the new-thread trampoline
 * and the resume path reach here before handing control to a client. */
static void reap(void) {
    for (unsigned i = 1; i < WORKER_LIMIT; ++i) {
        if (workers[i].state != FINISHED) continue;
        if (i == current || !vm_free(workers[i].stack)) panic("invalid worker stack");
        workers[i] = (struct worker){0};
    }
}

void worker_yield(void) {
    struct worker *prev = &workers[current];
    if (prev->state == RUNNING) prev->state = READY;
    uint64_t now = ticks();
    for (unsigned offset = 1; offset <= WORKER_LIMIT; ++offset) {
        unsigned i = (current + offset) % WORKER_LIMIT;
        struct worker *w = &workers[i];
        if (w->state == SLEEPING && now - w->since >= w->delay) w->state = READY;
        if (w->state != READY) continue;
        w->state = RUNNING;
        if (i == current) return;
        current = i;
        w->switches++;
        context_switch(&prev->sp, w->sp);
        reap();
        return;
    }
    panic("desktop absent from run queue");
}

void worker_sleep(uint64_t delay) {
    if (!current) panic("desktop cannot sleep");
    if (delay) {
        struct worker *w = &workers[current];
        w->since = ticks();
        w->delay = delay;
        w->state = SLEEPING;
    }
    worker_yield();
}

_Noreturn void worker_run(unsigned misalignment) {
    if (misalignment) panic("worker ABI stack misalignment");
    struct worker *w = &workers[current];
    w->fn(w->arg);
    w->state = FINISHED;
    worker_yield();
    panic("resumed a finished worker");
}

static void probe(void *arg) {
    unsigned *sequence = arg;
    *sequence = *sequence * 10 + current;
    if (!check_context()) panic("worker register loss");
    *sequence = *sequence * 10 + current;
}

void scheduler_init(void) {
    if (workers[0].id) panic("scheduler initialized twice");
    workers[0] = (struct worker){.id=next_id++, .name="Desktop", .state=RUNNING};
    size_t free = memory_stats().free_pages;
    unsigned sequence = 0;
    if (!worker_start("Probe A",probe,&sequence) || !worker_start("Probe B",probe,&sequence))
        panic("worker stack allocation failed");
    if (!check_context() || sequence != 12) panic("scheduler first round failed");
    worker_yield();
    if (sequence != 1212 || memory_stats().free_pages != free || !memory_check())
        panic("scheduler stack recovery failed");
    klog("INFO","scheduler ready: cooperative, ABI, registers, round robin and stack reuse checked");
}
