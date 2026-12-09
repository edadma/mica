#include "test.h"
int main(void) {
    unsigned char src[6] = { 1, 0, 0x80, 0xFF, 7, 9 }, dst[8];
    memset(dst, 0xAA, 8);
    pp(memcpy(dst + 1, src, 6), dst);
    pm(dst, 8);
    return 0;
}
