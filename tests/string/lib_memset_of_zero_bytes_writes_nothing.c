#include "test.h"
int main(void) {
    unsigned char b[2] = { 3, 4 };
    pp(memset(b, 0, 0), b); pm(b, 2);
    return 0;
}
