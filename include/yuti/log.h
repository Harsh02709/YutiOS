#ifndef YUTI_LOG_H
#define YUTI_LOG_H
#include <stdarg.h>
#include <stddef.h>

void serial_init(void);
void klog(const char *level, const char *fmt, ...) __attribute__((format(printf,2,3)));
_Noreturn void panic(const char *fmt, ...) __attribute__((format(printf,1,2)));
size_t vformat(char *out, size_t cap, const char *fmt, va_list args);
size_t format(char *out, size_t cap, const char *fmt, ...) __attribute__((format(printf,3,4)));
#endif
