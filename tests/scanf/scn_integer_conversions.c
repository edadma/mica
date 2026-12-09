// `%d`, `%i`, `%o`, `%u`, `%x` and `%X` read strtol's subject sequences in their bases, white space
// first, a sign included; `%i` takes the base from the prefix, `0x` sixteen, `0` eight, else ten, and
// stops at the first character that is not a digit of it (C99 §7.19.6.2p12).
#include "test.h"
#include "scan_prelude.h"
int main(void) {
    int a = 0, b = 0, c = 0, d = 0, e = 0;
    unsigned u = 0;
    char ch = 0;
    pd(sscanf("  -42 +17 0x1F 017 99", "%d %d %i %i %i", &a, &b, &c, &d, &e)); pd(a); pd(b); pd(c); pd(d); pd(e); nl();
    pd(sscanf("777 65535 ff 0XFF -1 +0x7f", "%o %u %x %X %x %x", &a, &u, &b, &c, &d, &e)); pd(a); pu(u); pd(b); pd(c); pd(d); pd(e); nl();
    pd(sscanf("0x10 010 10 -0x10 -010", "%i%i%i%i%i", &a, &b, &c, &d, &e)); pd(a); pd(b); pd(c); pd(d); pd(e); nl();
    pd(sscanf("08", "%i%d", &a, &b)); pd(a); pd(b);
    pd(sscanf("0X1g", "%x%c", &a, &ch)); pd(a); pd(ch);
    pd(sscanf("019", "%o%d", &a, &b)); pd(a); pd(b);
    pd(sscanf("1a", "%d%c", &a, &ch)); pd(a); pd(ch);
    pd(sscanf("0", "%x", &a)); pd(a); pd(sscanf("-0", "%i", &a)); pd(a); nl();
    return 0;
}
