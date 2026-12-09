#include "test.h"
int main(void) {
    unsigned char b[4] = { 1, 2, 3, 4 };
    pp(memmove(b, b, 4), b);
    pp(memmove(b + 1, b, 0), b);
    pp(memmove(b, b + 1, 0), b);
    pm(b, 4);
    return 0;
}
