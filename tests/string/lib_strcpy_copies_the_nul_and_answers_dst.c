#include "test.h"
int main(void) {
    char b[8];
    memset(b, 'x', 8);
    pp(strcpy(b + 1, "abc"), b); pm(b, 8);
    pp(strcpy(b, ""), b); pm(b, 8);
    strcpy(b, "\xE9\x80"); pm(b, 4);
    return 0;
}
