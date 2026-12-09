// `%p` is `0x` and exactly four lowercase hex digits (`docs/libc.md` § printf subset), which the host
// does not share, so it is held to the text.
#include "test.h"
int main(void) {
    int n = printf("%p %p %p [%8p] [%-8p]", (void *)0, (void *)0x1234, (void *)0xBEEF, (void *)0x5, (void *)0xA0);
    nl(); pd((int16_t)n);
    return 0;
}
