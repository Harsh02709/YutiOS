#include <yuti/calc.h>
#include <stdint.h>

/* Fixed-point values are symmetric around zero, so negation always fits.
 * Wide intermediates cover products of two full-range magnitudes. */
typedef int64_t fixed;
typedef unsigned __int128 wide;
enum { SCALE = 1000000, MAX_DEPTH = 32, XOR = 256 };

struct parser {
    const char *at;
    const char *error;
};

static fixed fail(struct parser *p, const char *message) {
    if (!p->error)
        p->error = message;
    return 0;
}

static uint64_t magnitude(fixed x) {
    return (uint64_t)(x < 0 ? -x : x);
}

/* Compute a*b/d in raw units with one rounding step. Long division handles
 * wide numerators without requiring the compiler's hosted division helpers. */
static fixed ratio(struct parser *p, fixed a, fixed b, fixed d) {
    if (!d)
        return fail(p, "Division by zero");
    uint64_t divisor = magnitude(d);
    wide value = (wide)magnitude(a) * magnitude(b) + divisor / 2;
    uint64_t high = (uint64_t)(value >> 64);
    uint64_t low = (uint64_t)value;
    if (high >= divisor)
        return fail(p, "Overflow");

    uint64_t result = 0;
    if (!high) {
        result = low / divisor;
    } else {
        /* Remainder stays below divisor <= INT64_MAX, so doubling fits. */
        for (unsigned i = 64; i > 0; --i) {
            high = (high << 1) | ((low >> (i - 1)) & 1);
            result <<= 1;
            if (high >= divisor) {
                high -= divisor;
                ++result;
            }
        }
    }
    if (result > INT64_MAX)
        return fail(p, "Overflow");
    bool negative = (a < 0) ^ (b < 0) ^ (d < 0);
    return negative ? -(fixed)result : (fixed)result;
}

static fixed power(struct parser *p, fixed base, fixed exponent) {
    if (exponent % SCALE)
        return fail(p, "Integer exponent required");
    if (!base && !exponent)
        return fail(p, "Undefined power");
    uint64_t n = magnitude(exponent) / SCALE;
    if (exponent < 0)
        base = ratio(p, SCALE, SCALE, base);
    fixed result = SCALE;
    while (n && !p->error) {
        if (n & 1)
            result = ratio(p, result, base, SCALE);
        n >>= 1;
        if (n)
            base = ratio(p, base, base, SCALE);
    }
    return result;
}

static fixed factorial(struct parser *p, fixed value) {
    if (value < 0 || value % SCALE)
        return fail(p, "Factorial needs a nonnegative integer");
    fixed result = SCALE;
    for (fixed n = value / SCALE; n > 1; --n) {
        if (result > INT64_MAX / n)
            return fail(p, "Overflow");
        result *= n;
    }
    return result;
}

static wide raised(wide x, bool cube) {
    return cube ? x * x * x : x * x;
}

static fixed root(struct parser *p, fixed value, bool cube) {
    if (!cube && value < 0)
        return fail(p, "Negative square root");
    wide target = (wide)magnitude(value) * SCALE;
    if (cube)
        target *= SCALE;
    /* Scaled targets have fewer than 83 bits (square) or 103 bits (cube). */
    uint64_t low = 0, high = UINT64_C(1) << (cube ? 35 : 42);
    while (high - low > 1) {
        uint64_t mid = (low + high) / 2;
        if (raised(mid, cube) <= target)
            low = mid;
        else
            high = mid;
    }
    if (raised(2 * low + 1, cube) <= target * (cube ? 8 : 4))
        ++low;
    return value < 0 ? -(fixed)low : (fixed)low;
}

static bool unsigned_word(fixed x) {
    return x >= 0 && x % SCALE == 0 && x / SCALE <= UINT32_MAX;
}

static fixed apply(struct parser *p, int op, fixed x, fixed y) {
    switch (op) {
    case '+':
    case '-': {
        __int128 sum = (__int128)x + (op == '-' ? -y : y);
        if (sum > INT64_MAX || sum < -INT64_MAX)
            return fail(p, "Overflow");
        return (fixed)sum;
    }
    case '*': return ratio(p, x, y, SCALE);
    case '/': return ratio(p, x, SCALE, y);
    case '^': return power(p, x, y);
    }

    if (!unsigned_word(x) || !unsigned_word(y))
        return fail(p, "Unsigned 32-bit integer required");
    uint32_t a = x / SCALE, b = y / SCALE;
    if ((op == '<' || op == '>') && b >= 32)
        return fail(p, "Shift outside 0..31");
    switch (op) {
    case '<': return (fixed)(a << b) * SCALE;
    case '>': return (fixed)(a >> b) * SCALE;
    case '&': return (fixed)(a & b) * SCALE;
    case '|': return (fixed)(a | b) * SCALE;
    case XOR: return (fixed)(a ^ b) * SCALE;
    default: return fail(p, "Unknown operator");
    }
}

static void spaces(struct parser *p) {
    while (*p->at == ' ' || *p->at == '\t' || *p->at == '\n' || *p->at == '\r')
        ++p->at;
}

static bool take(struct parser *p, const char *token) {
    const char *s = p->at;
    while (*token)
        if (*s++ != *token++)
            return false;
    p->at = s;
    return true;
}

static int digit(char c) {
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    return 16;
}

static fixed number(struct parser *p) {
    int base = 10;
    if (take(p, "0x") || take(p, "0X"))
        base = 16;
    else if (take(p, "0b") || take(p, "0B"))
        base = 2;
    else if (take(p, "0o") || take(p, "0O"))
        base = 8;

    fixed whole = 0, fraction = 0;
    bool digits = false;
    while (digit(*p->at) < base) {
        int n = digit(*p->at++);
        if (whole > (INT64_MAX / SCALE - n) / base)
            return fail(p, "Overflow");
        whole = whole * base + n;
        digits = true;
    }
    if (base == 10 && take(p, ".")) {
        fixed place = SCALE;
        while (digit(*p->at) < 10) {
            int n = digit(*p->at++);
            place /= 10;
            if (!place && n)
                return fail(p, "At most six decimal places");
            fraction += n * place;
            digits = true;
        }
    }
    if (!digits)
        return fail(p, "Expected number");
    if (whole * SCALE > INT64_MAX - fraction)
        return fail(p, "Overflow");
    return whole * SCALE + fraction;
}

static int precedence(int op) {
    switch (op) {
    case '|': return 1;
    case XOR: return 2;
    case '&': return 3;
    case '<': case '>': return 4;
    case '+': case '-': return 5;
    case '*': case '/': return 6;
    /* Prefix signs bind at 7, below exponentiation. */
    case '^': return 8;
    case '!': case '%': return 9;
    default: return 0;
    }
}

static fixed expression(struct parser *p, int min_rank, unsigned depth);

static fixed atom(struct parser *p, unsigned depth) {
    spaces(p);
    if (take(p, "+"))
        return expression(p, 7, depth);
    if (take(p, "-"))
        return -expression(p, 7, depth);
    if (take(p, "~")) {
        fixed value = expression(p, 7, depth);
        if (!unsigned_word(value))
            return fail(p, "Unsigned 32-bit integer required");
        return (fixed)(~(uint32_t)(value / SCALE)) * SCALE;
    }
    if (take(p, "pi"))
        return 3141593;
    if (take(p, "e"))
        return 2718282;
    enum { GROUP, SQRT, CBRT, ABS } fn = GROUP;
    if (take(p, "sqrt"))
        fn = SQRT;
    else if (take(p, "cbrt"))
        fn = CBRT;
    else if (take(p, "abs"))
        fn = ABS;
    spaces(p);
    if (!take(p, "(")) {
        if (fn != GROUP)
            return fail(p, "Expected (");
        return number(p);
    }
    fixed value = expression(p, 1, depth);
    if (!take(p, ")"))
        return fail(p, "Expected )");
    if (fn == SQRT || fn == CBRT)
        return root(p, value, fn == CBRT);
    return fn == ABS ? (fixed)magnitude(value) : value;
}

/* Precedence climbing. Only powers associate right. The bound also covers
 * deeply nested parentheses, long chains of signs and function calls. */
static fixed expression(struct parser *p, int min_rank, unsigned depth) {
    if (depth >= MAX_DEPTH)
        return fail(p, "Expression too deep");
    fixed left = atom(p, depth + 1);
    while (!p->error) {
        spaces(p);
        int op = *p->at;
        if (op == 'x')
            op = XOR;
        int rank = precedence(op);
        if (rank < min_rank)
            break;
        if (op == '<' || op == '>' || op == XOR) {
            if (!take(p, op == '<' ? "<<" : op == '>' ? ">>" : "xor"))
                return fail(p, "Invalid operator");
        } else {
            ++p->at;
        }
        if (op == '!')
            left = factorial(p, left);
        else if (op == '%')
            left = ratio(p, left, 1, 100);
        else {
            fixed right = expression(p, rank + (op != '^'), depth + 1);
            if (!p->error)
                left = apply(p, op, left, right);
        }
    }
    return left;
}

static void format(fixed value, char *out) {
    uint64_t whole = magnitude(value) / SCALE;
    uint64_t fraction = magnitude(value) % SCALE;
    if (value < 0)
        *out++ = '-';
    char reverse[20];
    unsigned n = 0;
    do {
        reverse[n++] = '0' + whole % 10;
        whole /= 10;
    } while (whole);
    while (n)
        *out++ = reverse[--n];
    if (fraction)
        *out++ = '.';
    for (unsigned place = SCALE / 10; fraction; place /= 10) {
        *out++ = '0' + fraction / place;
        fraction %= place;
    }
    *out = 0;
}

bool calc_eval(const char *expr, char output[64]) {
    if (!output)
        return false;
    struct parser p = { .at = expr ? expr : "" };
    unsigned length = 0;
    while (length < 256 && p.at[length])
        ++length;
    fixed value = length == 256 ? fail(&p, "Expression too long") : expression(&p, 1, 0);
    if (!p.error && *p.at)
        fail(&p, "Unexpected input");
    if (p.error) {
        do {
            *output++ = *p.error;
        } while (*p.error++);
        return false;
    }
    format(value, output);
    return true;
}
