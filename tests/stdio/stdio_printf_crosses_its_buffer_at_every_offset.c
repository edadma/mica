// `printf` over a long run of conversions crosses its 32-byte buffer at every offset in turn; the
// count stays exact: call `i` writes `i` letters and a bar, 1 + 2 + … + 40 = 820 bytes in all.
#include "test.h"
int main(void) {
    int i, n, total = 0;
    for (i = 0; i < 40; i++) {
        n = printf("%.*s|", i, "abcdefghijklmnopqrstuvwxyz0123456789ABCD");
        total += n;
    }
    nl(); pd((int16_t)total);
    return 0;
}
