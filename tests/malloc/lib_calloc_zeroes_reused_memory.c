// `calloc` zeroes a block that was dirty when it was freed.
#include "test.h"
int main(void) {
    unsigned char *a = malloc(20), *b = malloc(20), *q;
    uint16_t s = 0, i;
    memset(a, 0xAB, 20); memset(b, 0xCD, 20);
    free(a); free(b);
    q = calloc(1, 40);
    for (i = 0; i < 40; i++) s += q[i];
    pu(s); free(q); nl();
    return 0;
}
