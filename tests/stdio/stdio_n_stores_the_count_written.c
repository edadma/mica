// `%n` writes nothing and stores through its argument the characters the call has written so far, in
// the signed type its length modifier names and nothing beside it — at the start, in the middle and
// at the end of a format, the arguments after it staying in step. It counts the characters a full
// buffer of snprintf had no room for (C99 §7.19.6.1p8).
#include "test.h"
#include <stddef.h>
int main(void) {
    char b[16];
    signed char c[3] = { 7, 7, 7 };
    short h[3] = { 7, 7, 7 };
    int n1 = -1, n2 = -1, n3 = -1, r, q;
    long ln = -1;
    long long lln = -1;
    intmax_t jn = -1;
    ptrdiff_t tn = -1;
    size_t zn = 7;
    r = sprintf(b, "%nab%d%ncd%n|%d", &n1, 12, &n2, &n3, 5); pd(r); pd(n1); pd(n2); pd(n3); ps(b); ps("."); nl();
    r = sprintf(b, "abc%hhn%hnd%ln%llne%jn%tn%znf", &c[1], &h[1], &ln, &lln, &jn, &tn, (void *)&zn);
    pd(r); pd(c[0]); pd(c[1]); pd(c[2]); pd(h[0]); pd(h[1]); pd(h[2]);
    pd(ln == 4); pd(lln == 4); pd(jn == 5); pd(tn == 5); pd(zn == 5); ps(b); ps("."); nl();
    r = snprintf(b, 4, "abcdef%n%d%n", &n1, 78, &n2); q = snprintf(NULL, 0, "xy%n", &n3);
    pd(r); pd(n1); pd(n2); pd(q); pd(n3); ps(b); ps("."); nl();
    r = printf("%d%n|%5s%n|", 42, &n1, "x", &n2); pd(r); pd(n1); pd(n2); ps("."); nl();
    return 0;
}
