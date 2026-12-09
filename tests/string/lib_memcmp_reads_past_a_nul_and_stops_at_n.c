#include "test.h"
int main(void) {
    sg(memcmp("ab\0x", "ab\0y", 4)); sg(memcmp("ab\0x", "ab\0y", 3));
    sg(memcmp("abc", "abd", 3)); sg(memcmp("abd", "abc", 3)); sg(memcmp("abc", "abc", 3));
    sg(memcmp("x", "y", 0)); sg(memcmp("bz", "az", 2));
    nl();
    return 0;
}
