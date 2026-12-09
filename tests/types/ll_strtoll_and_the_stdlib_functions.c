// `strtoll`, `strtoull`, `strtoimax` and `strtoumax` at their limits, with `errno` and the end pointer;
// `atoll`, `llabs`, `lldiv`, `imaxabs` and `imaxdiv`.
#include "test.h"
#include "wide_prelude.h"
#include <errno.h>
#include <inttypes.h>
static void sl(const char *s, int base) { char *end; long long v; errno = 0; v = strtoll(s, &end, base); pll(v); pd(errno == ERANGE); pd((int16_t)(end - s)); ps("| "); }
static void su(const char *s, int base) { char *end; unsigned long long v; errno = 0; v = strtoull(s, &end, base); pull(v); pd(errno == ERANGE); pd((int16_t)(end - s)); ps("| "); }
int main(void) {
    sl("9223372036854775807", 10); sl("9223372036854775808", 10); sl("-9223372036854775808", 10); sl("-9223372036854775809", 0); nl();
    sl("  +12abc", 10); sl("zz", 10); sl("0x7fffffffffffffff", 0); sl("0777777777777777777777", 0); sl("1y2p0ij32e8e7", 36); sl("-0x8000000000000001", 16); nl();
    su("18446744073709551615", 10); su("18446744073709551616", 10); su("-1", 10); su("0xFFFFFFFFFFFFFFFF", 16); su("99999999999999999999999", 0); su("-", 10); nl();
    pll(atoll(" -9223372036854775807")); pll(atoll("123456789012")); pll(llabs(-0x7FFFFFFFFFFFFFFFLL)); pll(llabs(42)); pll(imaxabs(-5)); nl();
    { lldiv_t d = lldiv(-100000000007LL, 10); imaxdiv_t e = imaxdiv(100000000007LL, -10); lldiv_t f = lldiv(LLONG_MIN, 3);
      pll(d.quot); pll(d.rem); pll(e.quot); pll(e.rem); pll(f.quot); pll(f.rem); nl(); }
    { char *end; errno = 0; pll(strtoimax("-77x", &end, 10)); pd((int16_t)(*end)); pull(strtoumax("777", 0, 8)); pd(errno); nl(); }
    return 0;
}
