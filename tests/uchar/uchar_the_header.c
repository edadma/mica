// uchar.h (C11 §7.28): char16_t is the same type as uint_least16_t and char32_t as uint_least32_t
// (§7.28p2), 16 and 32 bits and unsigned; size_t is sizeof's type; mbstate_t is wchar.h's, whichever
// of uchar.h, wchar.h and stdio.h comes first and however often, and a zeroed one is the initial
// state; the four functions have §7.28.1's types.
#include <uchar.h>
#include <wchar.h>
#include <uchar.h>
#include "test.h"
int main(void) {
    mbstate_t st = { 0 };
    size_t (*m16)(char16_t *restrict, const char *restrict, size_t, mbstate_t *restrict) = mbrtoc16;
    size_t (*c16)(char *restrict, char16_t, mbstate_t *restrict) = c16rtomb;
    size_t (*m32)(char32_t *restrict, const char *restrict, size_t, mbstate_t *restrict) = mbrtoc32;
    size_t (*c32)(char *restrict, char32_t, mbstate_t *restrict) = c32rtomb;
    pd(_Generic((char16_t)0, uint_least16_t: 1, default: 0));
    pd(_Generic((char32_t)0, uint_least32_t: 1, default: 0));
    pd(_Generic(sizeof 0, size_t: 1, default: 0));
    pd(_Generic(&st, mbstate_t *: 1, default: 0)); ps(".\n");
    pd(sizeof(char16_t)); pd(sizeof(char32_t)); pu((char16_t)-1); printf("%lu ", (unsigned long)(char32_t)-1);
    pd((char16_t)-1 > 0); pd((char32_t)-1 > 0); pd(mbsinit(&st)); ps(".\n");
    pd(m16 == mbrtoc16); pd(c16 == c16rtomb); pd(m32 == mbrtoc32); pd(c32 == c32rtomb); ps(".\n");
    return 0;
}
