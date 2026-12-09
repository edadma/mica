// `snprintf` with n = 1 stores only the NUL, with n = 0 stores nothing — not even through a null
// pointer — and either way answers the full length, the conversions' padding counted.
#include "test.h"
int main(void) {
    char buf[4] = { 'X', 'X', 'X', 'X' };
    pd((int16_t)snprintf(buf, 1, "%8d|%-4s", 5, "ab")); pm(buf, 4);
    pd((int16_t)snprintf(buf, 0, "%8d|%-4s", 5, "ab")); pm(buf, 4);
    pd((int16_t)snprintf(NULL, 0, "%s", "")); pd((int16_t)snprintf(buf, 1, "")); pm(buf, 4);
    return 0;
}
