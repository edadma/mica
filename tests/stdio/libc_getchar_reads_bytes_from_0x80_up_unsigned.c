// A byte from 0x80 up is an `unsigned char` value, never sign-extended into EOF (C99 §7.19.7.6).
#include "test.h"
int main(void) {
    int c;
    while ((c = getchar()) != EOF) pd(c);
    nl();
    return 0;
}
