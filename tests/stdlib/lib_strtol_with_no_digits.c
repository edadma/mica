// With no digits the end pointer is the string itself: nothing, blanks, a lone sign, and a `0x` with no
// hexadecimal digit after it, which is the subject `0` and stops at the `x`. `errno` is left out: the
// host's library sets EINVAL where there are no digits, which C99 does not ask (`lib_strto_with_no_digits_leaves_errno`).
#include "test.h"
#include "stdlib_prelude.h"
static void sn(const char *s, int base) { char *end; long v = strtol(s, &end, base); printf("%ld %d|", v, (int)(end - s)); }
static void un(const char *s, int base) { char *end; unsigned long v = strtoul(s, &end, base); printf("%lu %d|", v, (int)(end - s)); }
int main(void) {
    sn("", 10); sn("   ", 10); sn("-", 10); sn("+ 1", 10); sn("x", 16); sn("0x", 16); sn("0xg", 0); sn(" 0X", 0);
    un("", 0); un(" -", 0); un("0x", 0); printf("\n");
    return 0;
}
