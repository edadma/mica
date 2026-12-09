// A line of SSIZE_MAX bytes is stored; one byte more is EOVERFLOW, answered -1 with the error indicator
// set. The caller's buffer is SSIZE_MAX bytes and the NUL, which getdelim never grows past
// (POSIX.1-2024 getdelim). The `.in` of `_1` is 32767 a's, of `_2` 32768.
#include "test.h"
#include "posix_prelude.h"
#include <limits.h>
int main(void) {
    char *p = malloc(32768);
    size_t n = 32768;
    ssize_t r;
    errno = 0; r = getline(&p, &n, stdin); pd((int16_t)r); pd(errno == EOVERFLOW); pd(ferror(stdin) != 0); pu(n);
    pd(r > 0 && p[r - 1] == 'a' && p[r] == 0); pd(SSIZE_MAX); nl();
    return 0;
}
