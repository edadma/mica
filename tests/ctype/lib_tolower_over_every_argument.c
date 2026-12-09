#include "test.h"
static int f(int c) { return tolower(c); }
int main(void) {
    int c;
    for (c = EOF; c <= 255; c++) { pd(f(c)); if ((c & 15) == 15) nl(); }
    nl();
    return 0;
}
