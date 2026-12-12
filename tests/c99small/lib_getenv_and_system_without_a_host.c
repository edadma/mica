// There is no environment and no command processor: `getenv` gives NULL for every name, `system(NULL)`
// says there is none with 0 and leaves errno alone, and a command answers -1 having run nothing, with
// errno EAGAIN, as POSIX has it where no child process can be made (C99 §7.20.4.5, §7.20.4.6;
// `docs/libc.md` § Headers and scope).
#include "test.h"
#include <errno.h>
int main(void) {
    errno = 0;
    pd(getenv("PATH") == NULL); pd(getenv("") == NULL); pd(system(NULL)); pd(errno);
    pd(system("echo hi")); pd(errno == EAGAIN);
    errno = 0;
    pd(system("")); pd(errno == EAGAIN);
    ps(".");
    nl();
    return 0;
}
