// Bytes as elements of size 1, the bytes beside the array untouched.
#include "test.h"
#include "stdlib_prelude.h"
static int cmp8(const void *a, const void *b) { return *(const unsigned char *)a - *(const unsigned char *)b; }
int main(void) {
    unsigned char b[11] = { 0xAA, 200, 0, 255, 17, 128, 1, 17, 127, 0, 0xAA };
    qsort(b + 1, 9, 1, cmp8);
    pm(b, 11);
    return 0;
}
