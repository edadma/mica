// `putchar` answers what it wrote, `(unsigned char)c` (C99 §7.19.7.3), whatever the high byte of `c`.
#include "test.h"
int main(void) {
    pd(putchar(256 + 65)); pd(putchar(-191)); pd(putchar(-190)); pd(putchar('C')); pd(putchar(0x7F00 + 'D'));
    nl();
    return 0;
}
