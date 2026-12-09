#include "test.h"
int main(void) {
    unsigned char b[10] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
    pp(memmove(b, b + 3, 6), b);
    pm(b, 10);
    return 0;
}
