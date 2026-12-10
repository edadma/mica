// strerror_r of numbers past the old table: ENOTRECOVERABLE (131, the highest, "State not recoverable",
// 21 bytes) into a buffer of 64, of 22 (exactly the length and the NUL), of 21 (one short: ERANGE, 20
// bytes and the NUL), of 1 (only the NUL) and of 0 (untouched); ESRCH (3), the lowest new one; a number
// not defined, 132, EINVAL and "Unknown error"; errno left alone throughout.
#include "test.h"
#include <errno.h>
#include <string.h>
int main(void) {
    char b[64];
    errno = 5;
    memset(b, 'Q', sizeof b); pd(strerror_r(ENOTRECOVERABLE, b, 64)); ps(b); nl();
    memset(b, 'Q', sizeof b); pd(strerror_r(ENOTRECOVERABLE, b, 22)); ps(b); ps(" "); pd(b[22]); nl();
    memset(b, 'Q', sizeof b); pd(strerror_r(ENOTRECOVERABLE, b, 21)); ps(b); ps(" "); pd(b[20]); pd(b[21]); nl();
    memset(b, 'Q', sizeof b); pd(strerror_r(ENOTRECOVERABLE, b, 1)); pd(b[0]); pd(b[1]); nl();
    memset(b, 'Q', sizeof b); pd(strerror_r(ENOTRECOVERABLE, b, 0)); pd(b[0]); nl();
    memset(b, 'Q', sizeof b); pd(strerror_r(ESRCH, b, 64)); ps(b); nl();
    memset(b, 'Q', sizeof b); pd(strerror_r(132, b, 64)); ps(b); nl();
    memset(b, 'Q', sizeof b); pd(strerror_r(EWOULDBLOCK, b, 64)); ps(b); nl();
    pd(errno); nl();
    return 0;
}
