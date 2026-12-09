// `strerror_r` writes strerror's message and answers 0, or ERANGE when the message and its NUL do not
// fit — as much as fits written with a NUL, nothing for buflen 0 — or EINVAL for a number errno.h does
// not have, 0 among them, having written "Unknown error"; errno is left alone. The two numbers POSIX's
// functions here added have their messages (POSIX.1-2024 strerror_r).
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    char b[64];
    errno = 7;
    pd(strerror_r(ENOENT, b, sizeof b)); ps(b); nl();
    pd(strerror_r(ENOENT, b, 26)); ps(b); nl();
    pd(strerror_r(ENOENT, b, 25)); ps(b); nl();
    b[0] = 'Q'; pd(strerror_r(ENOENT, b, 0)); pd(b[0]); nl();
    pd(strerror_r(12345, b, sizeof b)); ps(b); nl();
    pd(strerror_r(0, b, sizeof b)); ps(b); nl();
    pd(strerror_r(-1, b, 3)); ps(b); nl();
    pd(strerror_r(EOVERFLOW, b, sizeof b)); ps(b); nl();
    pd(strerror_r(EAFNOSUPPORT, b, sizeof b)); ps(b); nl();
    pd(errno); nl();
    return 0;
}
