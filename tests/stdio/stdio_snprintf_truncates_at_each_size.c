// `snprintf` stores at most n - 1 bytes and a NUL, stores nothing when n is 0, and always answers the
// length the whole output would have: here 6, at n = 0, 1, 6 (one short), 7 (exact) and more.
#include "test.h"
static void at(size_t n) {
    char buf[16];
    int r;
    memset(buf, 'X', sizeof buf);
    r = snprintf(buf, n, "%s%d", "abc", 123);
    pd((int16_t)r); pm(buf, 8);
}
int main(void) {
    at(0); at(1); at(6); at(7); at(8);
    pd((int16_t)snprintf(NULL, 0, "%05d", 1)); nl();
    return 0;
}
