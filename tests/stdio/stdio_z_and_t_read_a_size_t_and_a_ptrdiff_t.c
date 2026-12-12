// The length modifiers `z` and `t` read a `size_t` and a `ptrdiff_t` (or the type of the other
// signedness the conversion asks for) before every integer conversion, with the flags, a width and a
// precision, and leave the arguments after them in step; the widest values print as they do through
// `ll`, whatever the width of the two types; and a wide format reads them the same way
// (C99 §7.19.6.1, §7.24.2.1).
#include "test.h"
#include <stddef.h>
#include <wchar.h>
static int same(const char *a, const char *b) { return strcmp(a, b) == 0; }
int main(void) {
    char a[4][32], b[4][32];
    static const char want[] = "12345 -12345 0xff";
    wchar_t w[32];
    int i, wide;
    printf("[%zu] [%zd] [%zx] [%zX] [%zo] [%zi] [%td] [%ti] [%tu] [%tx] [%to] [%tX]|\n", (size_t)12345, (size_t)-7,
           (size_t)0xbeef, (size_t)0xBEEF, (size_t)8, (size_t)-1, (ptrdiff_t)-12345, (ptrdiff_t)7, (ptrdiff_t)9,
           (ptrdiff_t)255, (ptrdiff_t)8, (ptrdiff_t)255);
    printf("[%8zu] [%-6td] [%+td] [%#zx] [%.5zu] [%08td] [%zu %d %td %d]|\n", (size_t)42, (ptrdiff_t)-42, (ptrdiff_t)42,
           (size_t)255, (size_t)42, (ptrdiff_t)-42, (size_t)1, 2, (ptrdiff_t)-3, 4);
    sprintf(a[0], "%zu", (size_t)SIZE_MAX); sprintf(b[0], "%llu", (unsigned long long)SIZE_MAX);
    sprintf(a[1], "%zx", (size_t)SIZE_MAX); sprintf(b[1], "%llx", (unsigned long long)SIZE_MAX);
    sprintf(a[2], "%td", (ptrdiff_t)PTRDIFF_MIN); sprintf(b[2], "%lld", (long long)PTRDIFF_MIN);
    sprintf(a[3], "%td", (ptrdiff_t)PTRDIFF_MAX); sprintf(b[3], "%lld", (long long)PTRDIFF_MAX);
    wide = swprintf(w, 32, L"%zu %td %#zx", (size_t)12345, (ptrdiff_t)-12345, (size_t)255) == (int)(sizeof want - 1);
    for (i = 0; wide && i < (int)sizeof want; i++)
        wide = w[i] == (wchar_t)want[i];
    printf("%d %d %d %d %d|\n", same(a[0], b[0]), same(a[1], b[1]), same(a[2], b[2]), same(a[3], b[3]), wide);
    return 0;
}
