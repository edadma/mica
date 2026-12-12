/* stdint.h's 32-bit types follow the target: on the LP64 host int32_t and uint32_t are int and
   unsigned int, four bytes, as are their least and fast types and uchar.h's char32_t; their limits
   and the INT32_C and UINT32_C constants have those types (C17 §7.20.2p1, §7.20.4.1p2); inttypes.h's
   32-bit printf and scanf macros carry no length modifier, so the host's printf reads, and its
   sscanf stores, exactly four bytes (§7.8.1); and endian.h's and arpa/inet.h's 32-bit byte swaps wrap
   at 2^32. Beside them: wint_t is unsigned int, so WINT_MIN and WINT_MAX are unsigned int constants
   (§7.20.3p2), and sig_atomic_t stays a signed char. */
#include <arpa/inet.h>
#include <endian.h>
#include <inttypes.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <uchar.h>
#include <wchar.h>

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
    TYPE(int32_t);
    TYPE(uint32_t);
    TYPE(int_least32_t);
    TYPE(uint_least32_t);
    TYPE(int_fast32_t);
    TYPE(uint_fast32_t);
    TYPE(char32_t);
    TYPE(wint_t);
    TYPE(sig_atomic_t);
    printf("char32_t is uint_least32_t: %d\n", _Generic((char32_t)0, uint_least32_t: 1, default: 0));

    OF(INT32_MIN);
    OF(INT32_MAX);
    OF(UINT32_MAX);
    OF(INT_LEAST32_MIN);
    OF(UINT_LEAST32_MAX);
    OF(INT_FAST32_MAX);
    OF(UINT_FAST32_MAX);
    OF(INT32_C(1));
    OF(UINT32_C(1));
    OF(WINT_MIN);
    OF(WINT_MAX);
    OF(SIG_ATOMIC_MAX);
    printf("%d %d %u\n", INT32_MIN, INT32_MAX, UINT32_MAX);
    printf("%u %u %d\n", WINT_MIN, WINT_MAX, SIG_ATOMIC_MIN);
    printf("%d %u\n", INT32_C(-7), UINT32_C(4294967295));

    int32_t lo = INT32_MIN, hi = INT32_MAX;
    uint32_t top = UINT32_MAX;
    printf("PRI: %" PRId32 " %" PRIi32 " %" PRIu32 " %" PRIo32 " %" PRIx32 " %" PRIX32 "\n", lo, hi, top, top,
        top, (uint32_t)0xABCDEF01u);
    printf("LEAST/FAST: %" PRIdLEAST32 " %" PRIuLEAST32 " %" PRIxFAST32 " %" PRIdFAST32 "\n",
        (int_least32_t)lo, (uint_least32_t)top, (uint_fast32_t)0xDEADBEEFu, (int_fast32_t)hi);

    /* Each scan stores into the first of two words and leaves the second, a guard, as it was. */
    int32_t s[2] = {0, 0x5A5A5A5A};
    uint32_t u[2] = {0, 0xA5A5A5A5u};
    int n;

    n = sscanf("-2147483648", "%" SCNd32, &s[0]);
    printf("SCNd32: %d %" PRId32 " %" PRIx32 "\n", n, s[0], (uint32_t)s[1]);
    n = sscanf("0x7fffffff", "%" SCNi32, &s[0]);
    printf("SCNi32: %d %" PRId32 " %" PRIx32 "\n", n, s[0], (uint32_t)s[1]);
    n = sscanf("4294967295", "%" SCNu32, &u[0]);
    printf("SCNu32: %d %" PRIu32 " %" PRIx32 "\n", n, u[0], u[1]);
    n = sscanf("deadbeef", "%" SCNx32, &u[0]);
    printf("SCNx32: %d %" PRIx32 " %" PRIx32 "\n", n, u[0], u[1]);
    n = sscanf("37777777776", "%" SCNo32, &u[0]);
    printf("SCNo32: %d %" PRIo32 " %" PRIx32 "\n", n, u[0], u[1]);
    n = sscanf("-5", "%" SCNdLEAST32, &s[0]);
    printf("SCNdLEAST32: %d %" PRId32 " %" PRIx32 "\n", n, s[0], (uint32_t)s[1]);
    n = sscanf("1234", "%" SCNuFAST32, &u[0]);
    printf("SCNuFAST32: %d %" PRIu32 " %" PRIx32 "\n", n, u[0], u[1]);

    OF(htonl(0));
    OF(be32toh(0));
    printf("htonl: %" PRIx32 "\n", htonl(0x11223344u));
    printf("ntohl: %" PRIx32 "\n", ntohl(0xFF000000u));
    printf("htobe32: %" PRIx32 "\n", htobe32(0x80000001u));
    printf("be32toh: %" PRIx32 "\n", be32toh(0x000000FFu));
    printf("htole32: %" PRIx32 "\n", htole32(0x89ABCDEFu));
    return 0;
}
