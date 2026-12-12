// Where wchar_t is wider than 16 bits, the wctype.h functions meet characters above U+FFFF. In the
// "C" locale a wide character below 0x80 is in ctype.h's classes and every other in none, so U+1F600,
// U+20000, U+10400 (Deseret capital long I) and U+10428 (its small letter), U+E0041, U+10FFFF and a
// character of an unassigned plane are in none of the twelve classes, whether named by function,
// by `wctype` and `iswctype`, and are mapped by neither `towupper` nor `towlower`, nor by `towctrans`
// with either `wctrans` mapping; a wint_t as wide as WEOF's own value is none too. Each line names
// what it checks and says ok. A target whose wchar_t is of 16 bits has no such characters and says
// so instead.
#include <stdio.h>
#include <wchar.h>
#include <wctype.h>

#if WCHAR_MAX > 0xFFFF
static void chk(const char *what, int ok) { printf("%s: %s\n", what, ok ? "ok" : "WRONG"); }

static const wint_t cs[] = { 0x10000, 0x1F600, 0x20000, 0x2FFFF, 0x10400, 0x10428, 0xE0041, 0x50000, 0x10FFFF };
#define N ((int)(sizeof cs / sizeof cs[0]))

static const char *const names[12] = { "alnum", "alpha", "blank", "cntrl", "digit", "graph", "lower", "print", "punct", "space", "upper", "xdigit" };
static int (*const fs[12])(wint_t) = { iswalnum, iswalpha, iswblank, iswcntrl, iswdigit, iswgraph, iswlower, iswprint, iswpunct, iswspace, iswupper, iswxdigit };

int main(void)
{
    int i, f, none = 1, viaclass = 1;
    wctrans_t lo = wctrans("tolower"), up = wctrans("toupper");

    for (f = 0; f < 12; f++)
        for (i = 0; i < N; i++) {
            if (fs[f](cs[i]))
                none = 0;
            if (iswctype(cs[i], wctype(names[f])))
                viaclass = 0;
        }
    chk("no function classifies a supplementary character", none);
    chk("no named class holds one", viaclass);
    chk("iswalpha of U+1F600, U+20000", !iswalpha(0x1F600) && !iswalpha(0x20000));
    chk("iswprint of U+10FFFF and U+1F600", !iswprint(0x10FFFF) && !iswprint(0x1F600));
    chk("iswspace of U+E0020 and U+10FFFF", !iswspace(0xE0020) && !iswspace(0x10FFFF));
    chk("iswupper and iswlower of Deseret", !iswupper(0x10400) && !iswlower(0x10428) && !iswupper(0x10428) && !iswlower(0x10400));
    chk("class 0 holds none", !iswctype(0x20000, 0) && !iswctype(0x20000, 13));
    chk("the ASCII neighbours still classify", iswalpha(L'a') && iswprint(L'~') && iswspace(L' ') && !iswalpha(0x80));
    {
        int same = 1;

        for (i = 0; i < N; i++)
            if (towupper(cs[i]) != cs[i] || towlower(cs[i]) != cs[i])
                same = 0;
        chk("towupper and towlower leave them", same);
    }
    chk("towupper of Deseret small letter", towupper(0x10428) == 0x10428);
    chk("towlower of Deseret capital letter", towlower(0x10400) == 0x10400);
    {
        int same = 1;

        for (i = 0; i < N; i++)
            if (towctrans(cs[i], lo) != cs[i] || towctrans(cs[i], up) != cs[i] || towctrans(cs[i], 0) != cs[i])
                same = 0;
        chk("towctrans leaves them", lo == 1 && up == 2 && same);
    }
    chk("the ASCII mappings still work", towupper(L'a') == L'A' && towlower(L'Z') == L'z' && towctrans(L'q', up) == L'Q');
    chk("WEOF is in none and maps to itself", !iswalpha(WEOF) && !iswprint(WEOF) && towupper(WEOF) == WEOF && towlower(WEOF) == WEOF);
    return 0;
}
#else
int main(void)
{
    puts("16-bit wchar_t: not applicable");
    return 0;
}
#endif
