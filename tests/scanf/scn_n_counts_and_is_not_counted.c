// `%n` stores the characters read so far, in the type its modifier names, takes no input, assigns
// nothing the count includes and cannot fail; C99's EXAMPLE 4 (§7.19.6.2p24).
#include "test.h"
#include "scan_prelude.h"
int main(void) {
    int n1 = -1, n2 = -1, x = 0, d1 = 9, d2 = 9, i;
    signed char cs[3] = { 7, 7, 7 };
    long ln = 0;
    long long lln = 0;
    pd(sscanf("  ab 12", " ab%n %d%n", &n1, &x, &n2)); pd(n1); pd(x); pd(n2);
    i = sscanf("123", "%d%n%n%d", &d1, &n1, &n2, &d2); pd(i); pd(d1); pd(n1); pd(n2); pd(d2); nl();
    pd(sscanf("abc", "abc%hhn", &cs[1])); pd(cs[0]); pd(cs[1]); pd(cs[2]);
    pd(sscanf("abcd", "ab%lncd%lln", &ln, &lln)); printf("%ld %lld ", ln, lln);
    pd(sscanf("", "%n", &n1)); pd(n1); pd(sscanf("", "%n%d", &n1, &x)); nl();
    return 0;
}
