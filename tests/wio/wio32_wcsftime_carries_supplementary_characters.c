// Where wchar_t is wider than 16 bits, `wcsftime` copies a character of the format past U+FFFF as it
// stands (U+1F600, U+20000, U+10400, U+10FFFF), beside the conversions it writes; a character after a
// `%` that no conversion names is written with the `%`, and an unassigned plane's character likewise;
// a format of only such characters is copied whole; output and its null wide character that do not
// fit in maxsize answer 0, each such character counting one position, not two. Each line names what
// it checks and says ok. A target whose wchar_t is of 16 bits has no such characters and says so
// instead.
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <wchar.h>

#if WCHAR_MAX > 0xFFFF
static void chk(const char *what, int ok) { printf("%s: %s\n", what, ok ? "ok" : "WRONG"); }

int main(void)
{
    static const wchar_t f1[] = { 0x1F600, L'%', L'Y', 0x20000, L'-', L'%', L'm', 0x10FFFF, 0 };
    static const wchar_t e1[] = { 0x1F600, L'2', L'0', L'2', L'4', 0x20000, L'-', L'0', L'1', 0x10FFFF, 0 };
    static const wchar_t f2[] = { 0x10400, 0x10428, 0x50000, 0 };
    static const wchar_t f3[] = { L'%', 0x1F600, L'%', 0x50000, L'%', L'%', 0 };
    static const wchar_t e3[] = { L'%', 0x1F600, L'%', 0x50000, L'%', 0 };
    struct tm t;
    wchar_t w[32];
    size_t n;

    memset(&t, 0, sizeof t);
    t.tm_year = 124;
    t.tm_mday = 2;
    t.tm_wday = 2;
    t.tm_hour = 13;
    n = wcsftime(w, 32, f1, &t);
    chk("format with supplementary characters", n == 10 && !wmemcmp(w, e1, 11));
    chk("exactly fits", wcsftime(w, 11, f1, &t) == 10 && !wmemcmp(w, e1, 11));
    memset(w, 0x55, sizeof w);
    chk("one short answers 0", wcsftime(w, 10, f1, &t) == 0);
    chk("bytes would not fit but characters do", wcsftime(w, 11, f1, &t) == 10);
    n = wcsftime(w, 32, f2, &t);
    chk("a format of only such characters", n == 3 && !wmemcmp(w, f2, 4));
    n = wcsftime(w, 32, f3, &t);
    chk("a character after a percent no conversion names", n == 5 && !wmemcmp(w, e3, 6));
    chk("a lone supplementary character", wcsftime(w, 2, f2 + 2, &t) == 1 && w[0] == 0x50000 && w[1] == 0);
    chk("a lone one does not fit in one", wcsftime(w, 1, f2 + 2, &t) == 0);
    return 0;
}
#else
int main(void)
{
    puts("16-bit wchar_t: not applicable");
    return 0;
}
#endif
