// The functions no port's stub serves, each with the return value and errno POSIX.1-2024 gives it:
// getentropy -1 ENOSYS with the buffer untouched, for 0 bytes and GETENTROPY_MAX too, and EINVAL
// past GETENTROPY_MAX; crypt a null pointer with ENOSYS; encrypt and setkey errno ENOSYS, the block
// as it was; posix_openpt -1 ENOSYS; grantpt and unlockpt -1, EINVAL (22) for an open descriptor,
// none being a pseudo-terminal's, and EBADF (9) for one that is not open (-1, 99); ptsname a null
// pointer, ENOTTY (25) for an open descriptor and EBADF otherwise; ptsname_r returns EBADF for a
// descriptor not open whatever the name, then EINVAL for a null name, then ENOTTY, errno and the
// buffer left alone.
#include "test.h"
#include "posix_prelude.h"
#include "fd_prelude.h"
#include <unistd.h>
#include <limits.h>

int main(void) {
    unsigned char buf[4] = { 9, 9, 9, 9 };
    char block[64];
    char name[4] = "abc";
    char *p;
    int r;

    errno = 0; r = getentropy(buf, 4); pd(r); pd(errno); bytes(buf, 4);
    errno = 0; pd(getentropy(buf, 0)); pd(errno);
    errno = 0; pd(getentropy(buf, GETENTROPY_MAX)); pd(errno);
    errno = 0; pd(getentropy(buf, GETENTROPY_MAX + 1)); pd(errno);
    errno = 0; pd(getentropy(0, (size_t)-1)); pd(errno); eol();

    errno = 0; p = crypt("key", "ab"); pd(p == 0); pd(errno);
    memset(block, 1, 64);
    errno = 0; encrypt(block, 0); pd(errno); pd(block[0]); pd(block[63]);
    errno = 0; encrypt(block, 1); pd(errno);
    errno = 0; setkey(block); pd(errno); eol();

    errno = 0; pd(posix_openpt(2)); pd(errno);
    errno = 0; pd(grantpt(0)); pd(errno);
    errno = 0; pd(grantpt(-1)); pd(errno);
    errno = 0; pd(unlockpt(1)); pd(errno);
    errno = 0; pd(unlockpt(99)); pd(errno); eol();

    errno = 0; pt(ptsname(0)); pd(errno);
    errno = 0; pt(ptsname(-1)); pd(errno);
    errno = 0; pt(ptsname(99)); pd(errno); eol();
    errno = 0; pd(ptsname_r(0, name, sizeof name)); pd(errno); pt(name); pd(ptsname_r(-1, 0, 0)); pd(errno);
    pd(ptsname_r(99, name, sizeof name)); pd(ptsname_r(1, 0, 0)); pd(ptsname_r(1, name, 0)); pd(errno); pt(name); eol();
    return 0;
}
