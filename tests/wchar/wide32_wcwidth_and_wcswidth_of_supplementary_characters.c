// Where wchar_t is wider than 16 bits, `wcwidth` and `wcswidth` meet characters above U+FFFF. A
// printable character is one that iswprint classifies, and in the "C" locale that is space to ~ alone,
// so U+1F600, U+20000, U+10400, U+E0001, U+10FFFF and an unassigned plane's character are not
// printable: `wcwidth` is -1 for each and 0 for the null character alone; `wcswidth` is -1 where one
// of the n it reads is such a character and counts the printable ones before it otherwise, a character
// past n or past the null wide character never read. Each line names what it checks and says ok. A
// target whose wchar_t is of 16 bits has no such characters and says so instead.
#include <stdio.h>
#include <wchar.h>

#if WCHAR_MAX > 0xFFFF
static void chk(const char *what, int ok) { printf("%s: %s\n", what, ok ? "ok" : "WRONG"); }

int main(void)
{
    static const wchar_t sup[] = { 0x10000, 0x1F600, 0x20000, 0x2FFFF, 0x30000, 0x10400, 0x10428, 0xE0001, 0x50000, 0xF0000, 0x10FFFF };
    static const wchar_t a_emoji[] = { L'a', L'b', 0x1F600, L'c', 0 };
    static const wchar_t ascii[] = { L'a', L' ', L'~', 0 };
    static const wchar_t lead[] = { 0x20000, L'a', 0 };
    static const wchar_t cut[] = { L'a', 0, 0x1F600, 0 };
    int i, all = 1;

    for (i = 0; i < (int)(sizeof sup / sizeof sup[0]); i++)
        if (wcwidth(sup[i]) != -1)
            all = 0;
    chk("wcwidth is -1 for supplementary characters", all);
    chk("wcwidth of U+1F600", wcwidth(0x1F600) == -1);
    chk("wcwidth of U+20000", wcwidth(0x20000) == -1);
    chk("wcwidth of U+10400", wcwidth(0x10400) == -1);
    chk("wcwidth of U+10FFFF", wcwidth(0x10FFFF) == -1);
    chk("wcwidth of an unassigned plane", wcwidth(0x50000) == -1 && wcwidth(0xF0000) == -1);
    chk("wcwidth of the first and last ASCII", wcwidth(L' ') == 1 && wcwidth(L'~') == 1 && wcwidth(0) == 0);
    chk("wcswidth stops at a supplementary character", wcswidth(a_emoji, 4) == -1 && wcswidth(a_emoji, 8) == -1);
    chk("wcswidth counts what precedes n", wcswidth(a_emoji, 2) == 2 && wcswidth(a_emoji, 0) == 0);
    chk("wcswidth of one", wcswidth(lead, 1) == -1 && wcswidth(lead + 1, 1) == 1);
    chk("wcswidth stops at the null character", wcswidth(cut, 3) == 1 && wcswidth(cut, 100) == 1);
    chk("wcswidth of ASCII", wcswidth(ascii, 3) == 3);
    return 0;
}
#else
int main(void)
{
    puts("16-bit wchar_t: not applicable");
    return 0;
}
#endif
