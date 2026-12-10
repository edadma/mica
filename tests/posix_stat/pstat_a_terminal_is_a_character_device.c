// fstat of stdin, stdout and stderr, each a terminal: each is a character device, mode 020620
// (crw--w----), of 0 bytes and 0 blocks, its other members the fixed values (docs/libc.md § File
// status); fstat answers 0 and leaves errno as it was, 7. Each line: the answer, errno, then the
// status.
#include <errno.h>
#include <unistd.h>
#include "test.h"
#include "tm_prelude.h"
#include "fd_prelude.h"
#include "stat_prelude.h"
int main(void) {
    struct stat s;
    int fd;
    for (fd = STDIN_FILENO; fd <= STDERR_FILENO; fd++) {
        fill(&s); errno = 7;
        pd(fstat(fd, &s)); pd(errno); pst(&s); eol();
    }
    return 0;
}
