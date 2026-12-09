// Output longer than the console buffer goes out in several chunks, in order, interleaved correctly
// with `putchar`.
#include "test.h"
int main(void) {
    int n;
    putchar('<');
    n = printf("%s-%s-%40d-%-40s-%c", "0123456789abcdefghij", "klmnopqrstuvwxyz", -12345, "left", 'z');
    putchar('>'); nl(); pd((int16_t)n);
    return 0;
}
