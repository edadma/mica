// `mbsrtowcs` converts to the null character, storing it, and leaves *src null; stopped by len it
// leaves *src past the last character converted, at the null byte when that was the last; stopped by a
// bad sequence it answers (size_t)-1 with EILSEQ and leaves *src at the sequence. A null dst counts
// without storing and leaves *src alone. `mbstowcs` is the same from the initial state (C99 §7.24.6.4.1,
// §7.20.8.1).
#include "test.h"
#include "wchar_prelude.h"
static const char src[] = "a\xc3\xa9\xe2\x82\xac", bad[] = "ab\xff", bad3[] = "x\xe0\x80\x80";
int main(void) {
    wchar_t d[8];
    const char *p;
    mbstate_t st;
    memset(&st, 0, sizeof st);
    wmemset(d, 0xAAAA, 8); p = src; pz(mbsrtowcs(d, &p, 8, &st)); pd(p == NULL); pwn(d, 5); nl();
    wmemset(d, 0xAAAA, 8); p = src; pz(mbsrtowcs(d, &p, 2, &st)); pd((int16_t)(p - src)); pwn(d, 3);
    p = src; pz(mbsrtowcs(d, &p, 3, &st)); pd((int16_t)(p - src)); pd(*p == 0); pd(mbsinit(&st)); nl();
    p = src; pz(mbsrtowcs(NULL, &p, 0, &st)); pd(p == src);
    p = bad; errno = 0; wmemset(d, 0xAAAA, 8); pz(mbsrtowcs(d, &p, 8, &st)); pd(errno == EILSEQ); pd((int16_t)(p - bad)); pwn(d, 3); nl();
    p = bad3; pz(mbsrtowcs(d, &p, 8, &st)); pd((int16_t)(p - bad3)); p = bad3; pz(mbsrtowcs(NULL, &p, 0, &st)); pd(p == bad3);
    pz(mbstowcs(d, "x\xc3\xa9", 8)); pwn(d, 3); pz(mbstowcs(NULL, "\xe2\x82\xac\xe2\x82\xac", 0)); pz(mbstowcs(d, "\xc3", 8));
    pz(mbstowcs(d, "abc", 2)); pwn(d, 3); nl();
    return 0;
}
