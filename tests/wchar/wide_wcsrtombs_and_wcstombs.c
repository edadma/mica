// `wcsrtombs` converts to the null wide character, storing it, and leaves *src null; it never stores
// part of a character, so a len too small for the next one stops it there, *src at that wide
// character — the null one too; len 0 stores nothing. A surrogate answers (size_t)-1 with EILSEQ, *src
// left at it. A null dst counts the bytes. `wcstombs` is the same (C99 §7.24.6.4.2, §7.20.8.2).
#include "test.h"
#include "wchar_prelude.h"
static const wchar_t w[] = { 'a', 0xE9, 0x20AC, 0 }, bad[] = { 'x', 0xDC00, 'y', 0 };
int main(void) {
    char b[8];
    const wchar_t *q;
    memset(b, '#', 8); q = w; pz(wcsrtombs(b, &q, 8, NULL)); pd(q == NULL); pb(b, 8); nl();
    memset(b, '#', 8); q = w; pz(wcsrtombs(b, &q, 5, NULL)); pd((int16_t)(q - w)); pb(b, 5);
    memset(b, '#', 8); q = w; pz(wcsrtombs(b, &q, 6, NULL)); pd((int16_t)(q - w)); pb(b, 7); nl();
    q = w; pz(wcsrtombs(b, &q, 0, NULL)); pd(q == w); pz(wcsrtombs(NULL, &q, 0, NULL)); pd(q == w);
    memset(b, '#', 8); q = bad; errno = 0; pz(wcsrtombs(b, &q, 8, NULL)); pd(errno == EILSEQ); pd((int16_t)(q - bad)); pb(b, 2);
    q = bad; pz(wcsrtombs(NULL, &q, 0, NULL)); pd(q == bad); nl();
    memset(b, '#', 8); pz(wcstombs(b, w, 8)); pb(b, 7); pz(wcstombs(NULL, w, 0)); pz(wcstombs(b, bad, 8)); pz(wcstombs(b, w, 2)); pb(b, 3); nl();
    return 0;
}
