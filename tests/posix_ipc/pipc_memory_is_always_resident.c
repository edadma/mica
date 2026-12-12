// Memory is never paged out, so it is resident, which is all the locking functions promise
// (POSIX.1-2024): mlock and munlock of any range, mlockall of MCL_CURRENT, MCL_FUTURE or both, and
// munlockall answer 0 with errno untouched; mlockall of no flag or of a bit that is neither is -1
// with EINVAL (22). posix_madvise answers 0 for each of its five advices and EINVAL, as its return
// value with errno (7) left alone, for a number that is none. Each pair of the first two lines: the
// answer, errno (0 before the call).
#include <sys/mman.h>
#include <errno.h>
#include "test.h"
#include "fd_prelude.h"
#define E(x) (errno = 0, pd((int16_t)(x)), pd(errno))
int main(void) {
    char buf[8];

    E(mlock(buf, 8)); E(munlock(buf, 8)); E(mlock(NULL, 0)); E(mlockall(MCL_CURRENT)); E(mlockall(MCL_FUTURE));
    E(mlockall(MCL_CURRENT | MCL_FUTURE)); E(munlockall()); eol();
    E(mlockall(0)); E(mlockall(4)); E(mlockall(MCL_CURRENT | 8)); eol();
    errno = 7;
    pd(posix_madvise(buf, 8, POSIX_MADV_NORMAL)); pd(posix_madvise(buf, 8, POSIX_MADV_RANDOM)); pd(posix_madvise(buf, 8, POSIX_MADV_SEQUENTIAL));
    pd(posix_madvise(buf, 8, POSIX_MADV_WILLNEED)); pd(posix_madvise(buf, 8, POSIX_MADV_DONTNEED));
    pd(posix_madvise(buf, 8, 5)); pd(posix_madvise(buf, 8, -1)); pd(errno); eol();
    return 0;
}
