// `wcstod`, `wcstof` and `wcstold` read strtod's subject sequence from a wide string, rounded once:
// decimals, hexadecimals with binary exponents, inf and infinity, nan with and without its
// n-char-sequence, an exponent or a nan's parenthesis that is not complete left unread, and ERANGE past
// the largest value and for a result below the least that is not exact. A wide character past the basic
// character set ends the subject sequence. With `double` binary32 (`-mdouble=32`) `wcstod` and
// `wcstold` are `wcstof` (C99 §7.24.4.1.1, `docs/libc.md` § strtod).
#include "test.h"
#include "wchar_prelude.h"
static void bits(const void *p, int n) { const unsigned char *b = p; while (n--) { putchar("0123456789ABCDEF"[b[n] >> 4]); putchar("0123456789ABCDEF"[b[n] & 15]); } putchar(' '); }
static void wd(const wchar_t *s) { wchar_t *e; double d; errno = 0; d = wcstod(s, &e); bits(&d, sizeof d); pd((int16_t)(e - s)); pd(errno == ERANGE); }
static void wf(const wchar_t *s) { wchar_t *e; float f; errno = 0; f = wcstof(s, &e); bits(&f, sizeof f); pd((int16_t)(e - s)); pd(errno == ERANGE); }
int main(void) {
    wchar_t *e;
    static const wchar_t tenth[] = L"0.1";
    long double ld;
    wd(L"3.25"); wd(L"  +.5x"); wd(L"0x1.8p1"); wd(L"-0X.8P-1"); nl();
    wd(L"inf"); wd(L"-INFINITY"); wd(L"infinit"); wd(L"nan"); wd(L"-NaN(abc_1)"); wd(L"nan(x"); wd(L"nan(İ)"); nl();
    wd(tenth); wd(L"1.5e+"); wd(L"."); wd(L"1.5İ"); wd(L"İ"); wd(L"0x"); nl();
    wd(L"1e400"); wd(L"1e-400"); wd(L"0x1p-1074"); nl();
    wf(tenth); wf(L"0x1.fffffep127"); wf(L"1e39"); wf(L"-0"); nl();
    ld = wcstold(tenth, &e); bits(&ld, sizeof ld); pd((int16_t)(e - tenth)); nl();
    return 0;
}
