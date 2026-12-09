// `strncat` writes over `dst`'s terminator, appends at most `n` characters, stopping at `src`'s null
// one, and always ends with a null character; the bytes after it are untouched, and `n` 0 appends
// nothing (C99 §7.21.3.2).
#include "test.h"
static void show(const char *s, int n) { int i; for (i = 0; i < n; i++) putchar(s[i] ? s[i] : '.'); putchar(' '); }

int main(void) {
    char s[10] = "xx\0xxxxxx";
    char t[6] = "ab\0QQQ";
    pp(strncat(s, "abcde", 10), s); show(s, 10); nl();
    s[0] = '\0';
    pp(strncat(s, "abcdx", 10), s); show(s, 10);
    pp(strncat(s, "", 10), s); show(s, 10);
    pp(strncat(s, "abcde", 0), s); show(s, 10); nl();
    pp(strncat(s, "abcde", 3), s); show(s, 10);
    pp(strncat(t, "xy", 2), t); show(t, 6);
    t[2] = '\0';
    t[3] = 'Q';
    t[4] = 'Q';
    pp(strncat(t, "xyz", 1), t); show(t, 6); nl();
    return 0;
}
