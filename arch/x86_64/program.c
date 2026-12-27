#include "trap.h"
#include <yuti/elf.h>
#include <yuti/log.h>
#include <yuti/memory.h>
#include <yuti/paging.h>
#include <yuti/platform.h>
#include <yuti/user.h>

/* Only one synchronous launch on the boot CPU. The desktop never yields
 * while the user CR3 is active. No user pointers cross this interface. */
enum result { RUNNING, EXITED, FAULT, TIMEOUT, UNAVAILABLE };
static struct {
    bool active;
    enum result result;
    uintptr_t entry_top;
    uint64_t start, budget;
    char output[USER_OUTPUT];
    unsigned used;
} program;

static _Noreturn void finish(enum result result) {
    program.result = result;
    program.active = false;
    probe_leave();
}

void program_tick(void) {
    if (program.active && ticks()-program.start >= program.budget)
        finish(TIMEOUT);
}

bool program_trap(struct interrupt_frame *f) {
    if (!program.active || f->cs != USER_CS || f->ss != USER_SS ||
        (uintptr_t)f != program.entry_top - sizeof *f) return false;
    /* Only synchronous user exceptions belong to this program. Never
     * consume a machine check, NMI, double fault or supervisor fault. */
    if (f->vector == 0 || f->vector == 6 || f->vector == 12 ||
        f->vector == 13 || f->vector == 14) finish(FAULT);
    if (f->vector != USER_CALL) return false;
    if (f->rip < VM_PROBE_CODE || f->rip >= VM_PROBE_CODE+PAGE_SIZE ||
        f->rsp < VM_PROBE_STACK_TOP-PAGE_SIZE || f->rsp > VM_PROBE_STACK_TOP)
        finish(FAULT);
    switch (f->rax) {
    case USER_TICKS:
        f->rax = ticks();
        break;
    case USER_EXIT:
        finish(f->rdi == 0 ? EXITED : FAULT);
    case USER_PUTCHAR:
        if (f->rdi < ' ' || f->rdi > '~' || program.used >= USER_OUTPUT-1)
            finish(FAULT);
        program.output[program.used++] = (char)f->rdi;
        f->rax = 1;
        break;
    default:
        f->rax = UINT64_MAX;
        break;
    }
    return true;
}

static enum result run(struct elf_image image, uint64_t budget) {
    if (program.active) return UNAVAILABLE;
    size_t free = memory_stats().free_pages;
    void *stack = vm_alloc(8);
    if (!stack) return UNAVAILABLE;
    uint64_t root = vm_probe_create(image.text,image.length);
    if (!root) {
        if (!vm_free(stack)) panic("user stack rollback");
        return UNAVAILABLE;
    }
    program.active = true;
    program.result = RUNNING;
    program.used = 0;
    program.start = ticks();
    program.budget = budget;
    program.entry_top = (uintptr_t)stack + 8*PAGE_SIZE;
    user_entry_stack(program.entry_top);
    /* C entry follows SysV stack alignment, with a zero return slot. */
    probe_enter(root,image.entry,VM_PROBE_STACK_TOP-8);
    user_entry_stack(0);
    if (program.active || !vm_probe_destroy(root) || !vm_free(stack) ||
        memory_stats().free_pages != free || !memory_check())
        panic("user program cleanup failed");
    program.output[program.used] = 0;
    return program.result;
}

extern const uint8_t _binary_hello_elf_start[], _binary_hello_elf_end[];

const char *user_hello(void) {
    struct elf_image image;
    size_t size = (uintptr_t)_binary_hello_elf_end - (uintptr_t)_binary_hello_elf_start;
    if (!elf_load(_binary_hello_elf_start,size,&image))
        return "Invalid bundled ELF";
    enum result result = run(image,TICKS_PER_SECOND);
    if (result == EXITED) {
        klog("DEBUG","user ELF exited, frames recovered");
        return program.output;
    }
    if (result == TIMEOUT) return "Program timed out";
    if (result == UNAVAILABLE) return "Program resources unavailable";
    return "Program faulted";
}

void program_self_test(void) {
    /* Two trusted instruction fixtures exercise the same recovery path
     * used for a program fault and for a missed exit deadline. */
    static const uint8_t invalid[] = {0x0f,0x0b}; /* UD2 */
    static const uint8_t spin[] = {0xeb,0xfe};    /* JMP to self */
    if (run((struct elf_image){invalid,sizeof invalid,VM_PROBE_CODE},2) != FAULT ||
        run((struct elf_image){spin,sizeof spin,VM_PROBE_CODE},2) != TIMEOUT)
        panic("user program recovery failed");
    klog("INFO","user program fault and PIT timeout recovered");
}
