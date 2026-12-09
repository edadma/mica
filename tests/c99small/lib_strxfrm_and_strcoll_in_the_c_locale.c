// In the "C" locale `strcoll` orders as `strcmp` does, by unsigned char, and `strxfrm` copies the
// string with its null character only when it fits in `n` bytes, answering its length either way —
// so a null `dst` with `n` 0 is a length query (C99 §7.21.4.3, §7.21.4.5).
#include "test.h"
static void show(const char *s, int n) { int i; for (i = 0; i < n; i++) putchar(s[i] ? s[i] : '.'); putchar(' '); }

int main(void) {
    char s[12] = "xxxxxxxxxxx";
    sg(strcoll("abc", "abd")); sg(strcoll("abc", "abc")); sg(strcoll("b", "a")); sg(strcoll("", "a"));
    sg(strcoll("\xE9", "a")); sg(strcoll("a", "ab")); nl();
    pu(strxfrm(NULL, "123456789012", 0)); pu(strxfrm(s, "123456789012", 12)); show(s, 12); nl();
    pu(strxfrm(s, "1234567890", 11)); show(s, 12); pu(strxfrm(s, "abc", 3)); show(s, 12);
    pu(strxfrm(s, "abc", 4)); show(s, 12); pu(strxfrm(s, "", 1)); show(s, 12); nl();
    return 0;
}
