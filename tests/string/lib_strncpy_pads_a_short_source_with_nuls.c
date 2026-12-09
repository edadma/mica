#include "test.h"
int main(void) {
    char b[8];
    memset(b, 'x', 8);
    pp(strncpy(b, "ab", 6), b); pm(b, 8);
    memset(b, 'x', 8);
    strncpy(b, "", 3); pm(b, 8);
    return 0;
}
