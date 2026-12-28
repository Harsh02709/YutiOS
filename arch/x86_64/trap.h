#ifndef YUTI_X86_TRAP_H
#define YUTI_X86_TRAP_H
#include <stdbool.h>
#include <stdint.h>

/* Pushed in reverse order by vectors.asm, followed by the CPU frame. */
struct interrupt_frame {
    uint64_t r15, r14, r13, r12, r11, r10, r9, r8;
    uint64_t rbp, rdi, rsi, rdx, rcx, rbx, rax;
    uint64_t vector, error, rip, cs, flags, rsp, ss;
};

enum { USER_CALL = 0x80, USER_CS = 0x33, USER_SS = 0x2b };
void probe_enter(uint64_t root, uintptr_t rip, uintptr_t rsp);
_Noreturn void probe_leave(void);
bool program_trap(struct interrupt_frame *frame);
void program_tick(struct interrupt_frame *frame);
void program_self_test(void);
void user_entry_stack(uintptr_t top);
bool probe_trap(struct interrupt_frame *frame);
#endif
