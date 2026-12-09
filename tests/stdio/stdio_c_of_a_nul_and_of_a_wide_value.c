// `%c` writes the low byte of its `int`, a NUL among them, and counts it.
#include "test.h"
int main(void) {
    char buf[8];
    int n;
    memset(buf, 'X', sizeof buf);
    n = sprintf(buf, "a%cb%c", 0, 0x141);
    pd((int16_t)n); pm(buf, 6);
    return 0;
}
