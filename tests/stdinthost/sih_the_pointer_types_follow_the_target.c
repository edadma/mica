/* stdint.h's pointer-width limits follow the target: on the LP64 host intptr_t and ptrdiff_t are
   long and uintptr_t and size_t unsigned long, eight bytes, so INTPTR_MIN, INTPTR_MAX, PTRDIFF_MIN and
   PTRDIFF_MAX are long constants and UINTPTR_MAX and SIZE_MAX unsigned long ones, with the extremes of
   eight bytes (C17 §7.20.2.4, §7.20.3p2); inttypes.h's PTR printf macros take the l modifier, so the
   host's printf reads, and its sscanf stores, all eight bytes (§7.8.1); and a pointer survives a trip
   through intptr_t and uintptr_t (§7.20.1.4). limits.h's LONG_MIN, LONG_MAX and ULONG_MAX are
   likewise eight bytes' (§5.2.4.2.1), and SSIZE_MAX is ssize_t's, ptrdiff_t's maximum. */
#include <inttypes.h>
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#define NAME(x) _Generic((x), signed char: "signed char", short: "short", int: "int", long: "long", \
    long long: "long long", unsigned char: "unsigned char", unsigned short: "unsigned short", \
    unsigned int: "unsigned int", unsigned long: "unsigned long", unsigned long long: "unsigned long long", \
    default: "other")

/* The type t's size, signedness and name. */
#define TYPE(t) do { \
        t m = (t)-1; \
        printf("%s: %d %s %s\n", #t, (int)sizeof(t), m > 0 ? "unsigned" : "signed", NAME(m)); \
    } while (0)

/* The type of the expression x. */
#define OF(x) printf("%s: %s\n", #x, NAME(x))

int main(void)
{
    TYPE(intptr_t);
    TYPE(uintptr_t);
    TYPE(ptrdiff_t);
    TYPE(size_t);
    printf("intptr_t is ptrdiff_t: %d\n", _Generic((intptr_t)0, ptrdiff_t: 1, default: 0));
    printf("uintptr_t is size_t: %d\n", _Generic((uintptr_t)0, size_t: 1, default: 0));

    OF(INTPTR_MIN);
    OF(INTPTR_MAX);
    OF(UINTPTR_MAX);
    OF(PTRDIFF_MIN);
    OF(PTRDIFF_MAX);
    OF(SIZE_MAX);
    printf("%ld %ld %lu\n", INTPTR_MIN, INTPTR_MAX, UINTPTR_MAX);
    printf("%ld %ld %lu\n", PTRDIFF_MIN, PTRDIFF_MAX, SIZE_MAX);
    printf("MIN is -MAX - 1: %d %d\n", INTPTR_MIN == -INTPTR_MAX - 1, PTRDIFF_MIN == -PTRDIFF_MAX - 1);
    printf("UMAX is 2 MAX + 1: %d %d\n", UINTPTR_MAX == (uintptr_t)INTPTR_MAX * 2 + 1,
        SIZE_MAX == (size_t)PTRDIFF_MAX * 2 + 1);
    printf("in #if: %d\n",
#if INTPTR_MAX == 9223372036854775807 && UINTPTR_MAX == 18446744073709551615u && PTRDIFF_MIN < -2147483648
        1
#else
        0
#endif
    );

    intptr_t lo = INTPTR_MIN, hi = INTPTR_MAX;
    uintptr_t top = UINTPTR_MAX;
    printf("PRI: %" PRIdPTR " %" PRIiPTR " %" PRIuPTR " %" PRIoPTR " %" PRIxPTR " %" PRIXPTR "\n", lo, hi, top,
        top, top, (uintptr_t)0xABCDEF0123456789u);

    /* Each scan stores into the first of two words and leaves the second, a guard, as it was. */
    intptr_t s[2] = {0, 0x5A5A5A5A5A5A5A5A};
    uintptr_t u[2] = {0, 0xA5A5A5A5A5A5A5A5u};
    int n;

    n = sscanf("-9223372036854775808", "%" SCNdPTR, &s[0]);
    printf("SCNdPTR: %d %" PRIdPTR " %" PRIxPTR "\n", n, s[0], (uintptr_t)s[1]);
    n = sscanf("0x7fffffffffffffff", "%" SCNiPTR, &s[0]);
    printf("SCNiPTR: %d %" PRIdPTR " %" PRIxPTR "\n", n, s[0], (uintptr_t)s[1]);
    n = sscanf("18446744073709551615", "%" SCNuPTR, &u[0]);
    printf("SCNuPTR: %d %" PRIuPTR " %" PRIxPTR "\n", n, u[0], u[1]);
    n = sscanf("fedcba9876543210", "%" SCNxPTR, &u[0]);
    printf("SCNxPTR: %d %" PRIxPTR " %" PRIxPTR "\n", n, u[0], u[1]);
    n = sscanf("1" "77777" "77777" "77777" "77777" "6", "%" SCNoPTR, &u[0]);
    printf("SCNoPTR: %d %" PRIoPTR " %" PRIxPTR "\n", n, u[0], u[1]);

    /* limits.h's long limits, 64-bit here, and POSIX's SSIZE_MAX, ssize_t being ptrdiff_t's type. */
    OF(LONG_MIN);
    OF(LONG_MAX);
    OF(ULONG_MAX);
    OF(SSIZE_MAX);
    printf("%ld %ld %lu %ld\n", LONG_MIN, LONG_MAX, ULONG_MAX, SSIZE_MAX);
    printf("ULONG_MAX + 1 wraps: %d\n", ULONG_MAX + 1 == 0);
    printf("ssize_t: %d %d\n", (int)sizeof(ssize_t), SSIZE_MAX == PTRDIFF_MAX);

    int x = 42;
    int *p = (int *)(intptr_t)&x;
    int *q = (int *)(uintptr_t)&x;
    printf("round trip: %d %d %d\n", p == &x, q == &x, *p + *q);
    return 0;
}
