// `memchr` looks at exactly `n` bytes, the null one too when within them, for `(unsigned char)c`: 355,
// -157, -1 and 0x1FF find the bytes 99 and 255 (C99 §7.21.5.1).
#include "test.h"
int main(void) {
    static const char abcde[] = "abcde";
    static const unsigned char hi[] = { 1, 0xFF, 3, 0 };
    pp(memchr(abcde, 'c', 5), abcde); pp(memchr(abcde, 'a', 1), abcde); pp(memchr(abcde, 'a', 0), abcde);
    pp(memchr(abcde, '\0', 5), abcde); pp(memchr(abcde, '\0', 6), abcde); pp(memchr(abcde, 'e', 4), abcde);
    nl();
    pp(memchr(abcde, 'c' + 256, 5), abcde); pp(memchr(abcde, 'c' - 256, 5), abcde); pp(memchr(hi, -1, 4), hi);
    pp(memchr(hi, 255, 4), hi); pp(memchr(hi, 0x1FF, 4), hi); pp(memchr(hi, 0, 4), hi); pp(memchr(hi, 3, 2), hi);
    nl();
    return 0;
}
