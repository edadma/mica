// `mbsnrtowcs` is mbsrtowcs over at most nmc bytes: the whole string, a count that ends between two
// characters, one that cuts a character (read into the state and finished by the next call), len
// running out, a null dst, nmc 0 and a bad byte; `wcsnrtombs` is wcsrtombs over at most nwc wide
// characters: the whole, a count short of the null one, len too small for the next character, a null
// dst, nwc 0 and a surrogate (POSIX.1-2024 mbsnrtowcs, wcsnrtombs).
#include "test.h"
#include "text_prelude.h"
#include "posix_prelude.h"
#include <wchar.h>
static wchar_t w[6];
static mbstate_t st;
static void pw(uint16_t n) { uint16_t i; for (i = 0; i < n; i++) pu(w[i]); nl(); }
static void fresh(void) { memset(&st, 0, sizeof st); wmemset(w, L'x', 6); }
int main(void) {
    static const char in[] = "a\xc3\xa9\xe2\x82\xac";
    static const wchar_t ws[] = {0x61, 0xe9, 0x20ac, 0};
    static const wchar_t bad[] = {0x61, 0xd800, 0};
    const char *p, *base;
    const wchar_t *q;
    char out[8];
    fresh(); p = in; pd(mbsnrtowcs(w, &p, 7, 6, &st)); pd(p == 0); pw(5);
    fresh(); p = in; pd(mbsnrtowcs(w, &p, 3, 6, &st)); pd(p - in); pw(3);
    fresh(); p = in; pd(mbsnrtowcs(w, &p, 5, 6, &st)); pd(p - in); pd(mbsinit(&st) != 0);
    pd(mbsnrtowcs(w, &p, 2, 6, &st)); pd(p == 0); pw(2);
    fresh(); p = in; pd(mbsnrtowcs(w, &p, 7, 1, &st)); pd(p - in); pw(2);
    fresh(); p = in; pd(mbsnrtowcs(0, &p, 7, 0, &st)); pd(p - in); nl();
    p = in; pd(mbsnrtowcs(0, &p, 3, 0, &st)); pd(p - in); nl();
    p = in; pd(mbsnrtowcs(w, &p, 0, 6, &st)); pd(p - in); nl();
    base = p = "a\xffz"; errno = 0; pd(mbsnrtowcs(w, &p, 3, 6, &st) == (size_t)-1); pd(p - base); pd(errno == EILSEQ); nl();
    memset(&st, 0, sizeof st);
    q = ws; memset(out, 'x', 8); pd(wcsnrtombs(out, &q, 4, 8, &st)); pd(q == 0); pb(out, 8);
    q = ws; memset(out, 'x', 8); pd(wcsnrtombs(out, &q, 2, 8, &st)); pd(q - ws); pb(out, 4);
    q = ws; memset(out, 'x', 8); pd(wcsnrtombs(out, &q, 4, 4, &st)); pd(q - ws); pb(out, 4);
    q = ws; pd(wcsnrtombs(0, &q, 4, 0, &st)); pd(q - ws); pd(wcsnrtombs(0, &q, 1, 0, &st)); nl();
    q = ws; pd(wcsnrtombs(out, &q, 0, 8, &st)); pd(q - ws); nl();
    q = bad; errno = 0; pd(wcsnrtombs(out, &q, 3, 8, &st) == (size_t)-1); pd(q - bad); pd(errno == EILSEQ); nl();
    return 0;
}
