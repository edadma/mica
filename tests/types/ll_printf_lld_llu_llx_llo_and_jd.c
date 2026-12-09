// `printf`'s `ll` and `j` before every integer conversion, with flags, widths and precisions, beside
// arguments of every other width.
#include "test.h"
#include "wide_prelude.h"
#include <inttypes.h>
int main(void) {
    long long mn = LLONG_MIN, mx = LLONG_MAX; unsigned long long um = ULLONG_MAX; intmax_t j = -1234567890123LL; uintmax_t uj = 0xABCDEF0123ull;
    printf("%lld %lld %llu %llx %llX %llo %lli\n", mn, mx, um, um, 0xDEADBEEFCAFEull, um, -1LL);
    printf("%jd %ju %jx %llu %lld %llx\n", j, uj, uj, 0ull, 0LL, 0x8000000000000000ull);
    printf("[%25lld] [%-25lld] [%+lld] [% lld] [%025lld] [%.22lld] [%#llx] [%#llo] [%.0lld]\n", mn, mx, 5LL, 5LL, -42LL, mx, um, 8ull, 0LL);
    printf("%lld %d %ld %llu %hd %s %llx %c\n", 1LL, 2, -3L, 4ull, (short)-5, "six", 0x77ull, '8');
    printf("%" PRId64 " %" PRIu64 " %" PRIx64 " %" PRIX64 " %" PRIo64 " %" PRIdMAX " %" PRIi64 "\n", mn, um, um, 0xABCull, 8ull, j, mx);
    printf("[%*lld] [%-*.*llx]\n", 12, -77LL, 10, 6, 0xABCull);
    return 0;
}
