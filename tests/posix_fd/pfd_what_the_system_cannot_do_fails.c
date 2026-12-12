// dup, dup3, pipe, pipe2, ftruncate and truncate fail with ENOSYS, the system having no way to
// duplicate a descriptor, make a pipe or set a file's length, and dup2 with them but for a descriptor
// onto itself, which answers it; each checks first what its page checks: EBADF for an fd that is not
// open or a negative target, EINVAL for dup3's equal pair, a flag that is not the function's or a
// negative length. pipe and pipe2 leave the array alone (POSIX.1-2024 dup, pipe, ftruncate, truncate).
#include "test.h"
#include "fd_prelude.h"
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
static void e(long r, int want) { pd((int)r); pd(errno == want); errno = 0; }
static void ok(long r) { pd((int)r); pd(errno == 0); errno = 0; }
int main(void) {
    int p[2];
    p[0] = 7; p[1] = 8;
    errno = 0;
    e(dup(1), ENOSYS); e(dup(6), EBADF); e(dup(-1), EBADF); eol();
    ok(dup2(1, 1)); ok(dup2(0, 0)); e(dup2(6, 6), EBADF); e(dup2(1, 5), ENOSYS); e(dup2(1, -1), EBADF);
    e(dup2(6, 1), EBADF); eol();
    e(dup3(1, 1, 0), EINVAL); e(dup3(1, 5, O_APPEND), EINVAL); e(dup3(1, 5, O_CLOEXEC | O_CLOFORK), ENOSYS);
    e(dup3(6, 5, 0), EBADF); e(dup3(1, -1, O_CLOEXEC), EBADF); eol();
    e(pipe(p), ENOSYS); e(pipe2(p, O_CLOEXEC | O_CLOFORK | O_NONBLOCK), ENOSYS); e(pipe2(p, O_APPEND), EINVAL);
    pd(p[0]); pd(p[1]); eol();
    e(ftruncate(1, 0), ENOSYS); e(ftruncate(1, -1), EINVAL); e(ftruncate(6, 0), EBADF); e(truncate("f", 0), ENOSYS);
    e(truncate("f", -1L), EINVAL); eol();
    return 0;
}
