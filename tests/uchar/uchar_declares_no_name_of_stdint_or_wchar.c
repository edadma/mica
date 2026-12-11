// uchar.h alone declares its own names, char16_t, char32_t, size_t, mbstate_t and the four functions,
// and none of stdint.h's or wchar.h's (C11 §7.1.3): a program may take uint_least16_t, uint16_t,
// uint_least32_t, wchar_t, wint_t and mbrtowc for its own.
#include <uchar.h>
int putchar(int c);
static int uint_least16_t = 1, uint16_t = 2, uint_least32_t = 3, wchar_t = 4, wint_t = 5;
static int mbrtowc(int x) { return x + 6; }
int main(void) {
    char16_t a = 0xFFFF;
    char32_t b = 0xFFFFFFFF;
    size_t n = sizeof b;
    mbstate_t st = { 0 };
    size_t (*f)(char *restrict, char32_t, mbstate_t *restrict) = c32rtomb;
    putchar('0' + uint_least16_t + uint16_t + uint_least32_t + wchar_t + wint_t + mbrtowc(0) - 21);
    putchar('0' + (a == 0xFFFF) + (b == 0xFFFFFFFF) + (n == 4) + (st.__need == 0) + (f == c32rtomb));
    putchar('\n');
    return 0;
}
