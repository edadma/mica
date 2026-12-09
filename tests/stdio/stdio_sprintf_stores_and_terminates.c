#include "test.h"
int main(void) {
    char buf[32];
    int n;
    memset(buf, 'X', sizeof buf);
    n = sprintf(buf, "%d:%s:%x", -3, "ab", 255u);
    ps(buf); putchar(' '); pd((int16_t)n); pu(buf[n] == 0); pu(buf[n + 1] == 'X');
    n = sprintf(buf, "");
    pd((int16_t)n); pu(buf[0] == 0);
    return 0;
}
