// A field width bounds the characters an item may take, leading white space not counted: it can cut
// a number, a sign or a prefix off from its digits, and the rest is read by the next directive.
#include "test.h"
#include "scan_prelude.h"
int main(void) {
    int a = 7, b = 7;
    char s[8], t[8], ch = 0;
    pd(sscanf("12345", "%3d%d", &a, &b)); pd(a); pd(b); pd(sscanf("-123", "%2d%d", &a, &b)); pd(a); pd(b);
    pd(sscanf("0x1f", "%3x%d", &a, &b)); pd(a); pd(b); a = 7; pd(sscanf("0x1f", "%2x", &a)); pd(a);
    pd(sscanf("   42", "%2d", &a)); pd(a); pd(sscanf("-5", "%1d", &a)); pd(a); nl();
    pd(sscanf("abcdef", "%3s%s", s, t)); ps(s); ps(" "); ps(t); pd(sscanf("abcdef", "%2c%c", s, &ch)); show(s, 2); pd(ch);
    pd(sscanf("123456", "%2d%*2d%d", &a, &b)); pd(a); pd(b); nl();
    return 0;
}
