// `strspn` and `strcspn` measure the prefix in and out of the set, `strpbrk` finds the first byte in
// it; an empty set spans nothing, rejects nothing and is never found, an empty string gives 0 and
// NULL, and a byte from 0x80 up is a byte like any other (C99 §7.21.5.3, §7.21.5.4, §7.21.5.6).
#include "test.h"
int main(void) {
    static const char abcde[] = "abcde", abcdx[] = "abcdx", high[] = "ab\xFF";
    pu(strspn("abcde", "abc")); pu(strspn("abcde", "b")); pu(strspn("abcde", "edcba")); pu(strspn("abcde", ""));
    pu(strspn("", "abc")); pu(strspn("aaab", "a")); pu(strspn("\xE9\xE9" "a", "\xE9")); nl();
    pu(strcspn("abcde", "x")); pu(strcspn("abcde", "xyz")); pu(strcspn("abcdx", "x")); pu(strcspn("abcdx", "zyx"));
    pu(strcspn("abcde", "a")); pu(strcspn("abcde", "cba")); pu(strcspn("abcde", "")); pu(strcspn("", "a"));
    pu(strcspn(high, "\xFF")); nl();
    pp(strpbrk(abcde, "x"), abcde); pp(strpbrk(abcdx, "xyz"), abcdx); pp(strpbrk(abcdx, "zyx"), abcdx);
    pp(strpbrk(abcde, "cba"), abcde); pp(strpbrk(abcde, "ed"), abcde); pp(strpbrk(abcde, ""), abcde);
    pp(strpbrk("", "a"), abcde); pp(strpbrk(high, "\xFF"), high); nl();
    return 0;
}
