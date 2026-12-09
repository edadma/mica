#include "test.h"
int main(void) {
    unsigned char b[6] = { 9, 9, 9, 9, 9, 9 };
    pp(memset(b + 1, 256 + 65, 2), b); pm(b, 6);
    memset(b + 3, -1, 2); pm(b, 6);
    memset(b, 0x180, 1); pm(b, 6);
    return 0;
}
