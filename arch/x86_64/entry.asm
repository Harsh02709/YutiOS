bits 64
global _start
extern kernel_main
section .text
_start:
    cli
    cld
    lea rsp, [rel stack_top]
    xor ebp, ebp
    call kernel_main
.stop:
    cli
    hlt
    jmp .stop

section .bss
align 16
resb 128 * 1024
stack_top:
