// A negative `c` prints its low byte and answers it as a value from 0 to 255, never EOF; the bytes it
// prints are not UTF-8.
#include "test.h"
int main(void) {
    int a = putchar(-1), b = putchar(-128), c = putchar(0);
    nl();
    return a == 255 && b == 128 && c == 0 ? 7 : 1;
}
