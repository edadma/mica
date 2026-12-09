#include "test.h"
int main(void) {
    unsigned char a[4] = { 1, 2, 3, 4 }, b[4] = { 0, 0, 0, 0 };
    memmove(b, a, 4); pm(b, 4);
    memmove(a, "\x90\x91", 2); pm(a, 4);
    return 0;
}
