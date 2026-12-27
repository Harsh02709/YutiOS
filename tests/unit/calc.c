#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <yuti/calc.h>

static void check(const char *expr, const char *expected) {
    char out[64];
    bool ok = calc_eval(expr, out);
    if (ok != (expected != NULL) || (ok && strcmp(out, expected)) || !out[0]) {
        fprintf(stderr, "calc '%s' returned '%s', expected '%s'\n",
                expr ? expr : "(null)", out, expected ? expected : "error");
        assert(0);
    }
}

int main(void) {
    /* Section 28 acceptance cases */
    check("2 + 3 * 4", "14");
    check("(2 + 3) * 4", "20");
    check("-5 * -3", "15");
    check("0.1 + 0.2", "0.3");
    check("10 / 0", NULL);
    check("2 ^ 8", "256");
    check("sqrt(144)", "12");
    check("5!", "120");
    check("0b1010", "10");

    check(" 1 - 2 - 3 \t", "-4");
    check("12 / 2 / 3", "2");
    check(" .5000 + 2. ", "2.5");
    check("1/3", "0.333333");
    check("-2/3", "-0.666667");
    check("1 / -2000000", "-0.000001");
    check("-.000001 * -.5", "0.000001");
    check("2 ^ 3 ^ 2", "512");
    check("-2^2", "-4");
    check("(-2)^2", "4");
    check("2^-3", "0.125");
    check("200 * 15%", "30");
    check("0!", "1");
    check("2^3!", "64");
    check("15!", "1307674368000");
    check("sqrt(2)", "1.414214");
    check("sqrt ( 3^2 + 4^2 )", "5");
    check("cbrt(-125)", "-5");
    check("cbrt(.000002)", "0.012599");
    check("abs(-pi)", "3.141593");
    check("e", "2.718282");

    check("0xFf + 0o10", "263");
    check("~0", "4294967295");
    check("0x80000000 >> 31", "1");
    check("0xff << 28", "4026531840");
    check("0b1100 xor 0xA", "6");
    check("2 | 1 & 2", "2");
    check("1 << 2+1", "8");

    check("9223372036854.775807", "9223372036854.775807");
    check("-9223372036854.775807 * -1", "9223372036854.775807");
    check("9000000000000 / 9000000000000", "1");
    check("9000000000000 * 0.5", "4500000000000");
    check("sqrt(9000000000000)", "3000000");
    check("cbrt(8000000000000)", "20000");

    const char *invalid[] = {
        "", " \t", ".", "2..5", "3 4", "2 +", "+", "10/(1-1)", "1/(2",
        "(1))", "()","sqrt(-1)", "sqrt 4", "sqrt()", "(-1)!", "1.5!",
        "16!", "0^-1", "0^0", "2^.2", "1e2", "0x", "0b102", "0o8", "0xZZ",
        "1 < 3", "1 << 32", "1 >> -1", "1 & -1", "~0.5", "~4294967296",
        "1.0000001", "9223372036854.775808", "9223372036855", "33333333333333",
        "9223372036854.775807 + 0.000001", "-9223372036854.775807 - 0.000001",
        "9223372036854.775807 / .000001", "9223372036854.775807 * 2",
        "9000000000000 ^ 2", "2^9223372036854", "99999999999999999999999999",
        "----------------------------------1",
    };
    for (size_t i = 0; i < sizeof invalid / sizeof *invalid; ++i)
        check(invalid[i], NULL);
    char limit[257];
    memset(limit, '0', 256);
    limit[256] = 0;
    check(limit, NULL);
    limit[255] = 0;
    check(limit, "0");
    check(NULL, NULL);
    puts("calc: arithmetic, roots, powers, factorial, bitwise, bounds and errors passed");
    return 0;
}
