#include "test.h"
int main(void) {
    unsigned char dst[3] = { 5, 6, 7 };
    pp(memcpy(dst, "xyz", 0), dst);
    pm(dst, 3);
    return 0;
}
