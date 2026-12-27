/* Built and linked separately. No libc, kernel symbols or shared pointers. */
#include <stdint.h>
#include <yuti/user.h>

static uint64_t request(uint64_t number, uint64_t value) {
    __asm__ volatile("int $0x80" : "+a"(number) : "D"(value) : "memory", "cc");
    return number;
}

static void print(const char *text) {
    while (*text)
        request(USER_PUTCHAR, (unsigned char)*text++);
}

__attribute__((section(".text.start"))) _Noreturn void _start(void) {
    uint64_t ticks = request(USER_TICKS, 0);
    unsigned short cs;
    __asm__ volatile("mov %%cs,%0" : "=r"(cs));
    print("Hello from ring ");
    request(USER_PUTCHAR, '0' + (cs & 3));
    print(" at tick ");
    char digits[20];
    unsigned n = 0;
    do {
        digits[n++] = '0' + ticks % 10;
        ticks /= 10;
    } while (ticks);
    while (n) request(USER_PUTCHAR, digits[--n]);
    request(USER_EXIT, 0);
    __builtin_trap();
}
