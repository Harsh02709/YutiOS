#ifndef YUTI_CALC_H
#define YUTI_CALC_H

#include <stdbool.h>

/*
 * Evaluate at most 255 expression bytes. Always writes a NUL-terminated
 * decimal result or error message given a 64-byte output buffer. Fixed
 * precision of six decimal places, round nearest with ties away from zero.
 * Supports + - * / ^ (integer powers), postfix ! %, sqrt, cbrt, abs, pi, e.
 * Use 0b, 0o, 0x for binary, octal, hex. Bitwise ~ & xor | << >> use
 * unsigned 32-bit operands with zero fill and discard shifted-out bits.
 */
bool calc_eval(const char *expr, char output[64]);

#endif
