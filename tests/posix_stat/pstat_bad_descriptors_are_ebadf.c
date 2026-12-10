// fstat of an fd that is not open is -1 with EBADF, the buffer untouched: -1, fds never opened (5, 7,
// 8, 100), one past the stubs' word with a 32-bit int (65536) or the least with a 16-bit one, and
// stdin once closed. Each line: the answer, whether errno is EBADF, whether the buffer is untouched.
#include <errno.h>
#include <unistd.h>
#include "test.h"
#include "tm_prelude.h"
#include "fd_prelude.h"
#include "stat_prelude.h"
static void bad(int fd) { struct stat s; fill(&s); errno = 0; pd(fstat(fd, &s)); pd(errno == EBADF); pd(untouched(&s)); eol(); }
int main(void) {
    long wide = 65536L;
    bad(-1); bad(5); bad(7); bad(8); bad(100);
    bad(sizeof(int) > 2 ? (int)wide : -32767 - 1);
    close(STDIN_FILENO); bad(STDIN_FILENO);
    return 0;
}
