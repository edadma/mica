// There is no environment and no command processor: `getenv` gives NULL for every name, `system(NULL)`
// says there is none with 0, and a command answers -1 having run nothing, errno untouched (C99
// §7.20.4.5, §7.20.4.6; `docs/libc.md` § Headers and scope).
#include "test.h"
#include <errno.h>
int main(void) {
    errno = 0;
    pd(getenv("PATH") == NULL); pd(getenv("") == NULL); pd(system(NULL)); pd(system("echo hi")); pd(system(""));
    pd(errno);
    nl();
    return 0;
}
