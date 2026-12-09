// `putchar` writes the low byte of its argument and answers it as an `unsigned char`, whatever the
// high byte (C99 §7.19.7.3).
#include "test.h"
int main(void) {
    int a = putchar('A');
    int b = putchar(0x142);
    int c = putchar(-190);
    int d = putchar(0);
    nl();
    pd(a); pd(b); pd(c); pd(d); nl();
    return 0;
}
