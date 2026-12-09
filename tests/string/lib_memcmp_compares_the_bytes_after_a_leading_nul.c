#include "test.h"
int main(void) {
    pd(memcmp("abc", "abd", 3) < 0 ? -1 : 1);
    pd(memcmp("\x00\x10", "\x00\x05", 2) > 0);
    nl();
    return 0;
}
