// `%p` prints every byte of a pointer, whatever a pointer's width: `0x` and two lowercase hex digits
// for each byte of a `void *`, the digits its value has as a `uintptr_t`. Each pointer is held to the
// text made here by hand and not to a literal, so the program says the same at every width: a pointer
// of all ones, which no narrower type holds, two of alternate bits, a local's address and a null
// pointer. Each pair: the count answered is that of the text, and the text is the same.
#include "test.h"
static void eol(void) { putchar('.'); nl(); }
static void by_hand(char *s, const void *p) {
    uintptr_t v = (uintptr_t)p;
    uint16_t i, n = 2 * sizeof(void *);
    s[0] = '0'; s[1] = 'x'; s[2 + n] = '\0';
    for (i = n; i > 0; i--) { s[1 + i] = "0123456789abcdef"[v & 15]; v >>= 4; }
}
static void one(const void *p) {
    char got[2 + 2 * sizeof(void *) + 40], want[2 + 2 * sizeof(void *) + 1];
    int r = sprintf(got, "%p", (void *)p);
    by_hand(want, p);
    pd(r == (int)(2 + 2 * sizeof(void *))); pd(strcmp(got, want) == 0);
}
int main(void) {
    int local;
    uintptr_t ones = (uintptr_t)-1;
    one((void *)ones); one((void *)(ones / 3)); one((void *)(ones / 3 * 2)); one(&local); one(NULL); eol();
    return 0;
}
