#include "test.h"
static int f(int c) { return isdigit(c); }
int main(void) {
    int c;
    for (c = EOF; c <= 255; c++) putchar(f(c) ? '1' : '0');
    nl();
    return 0;
}
