/* mkostemp: a file made and opened for reading and writing under a name no file has — template with
   its last six characters, which must be XXXXXX, written over (POSIX.1-2024 mkdtemp, docs/libc.md
   § Paths). The six are a count in decimal, 000000 on, kept across calls; each name is opened through
   the _open stub with O_CREAT and O_EXCL, mode 0600, so a name a file holds is passed over and the
   next tried, TMP_MAX names a call. flags may hold O_APPEND, O_CLOEXEC, O_SYNC, O_DSYNC and O_RSYNC;
   O_APPEND reaches the stub, the rest ask what is already so (no exec, every write the host's).
   Answers the descriptor, errno as it was; or -1 with errno EINVAL for a template that does not end
   in XXXXXX (left as it was) or flags with other bits, the open's error otherwise (EEXIST once the
   names are spent), the template's six characters then being the last name tried. */
#include <stdlib.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include "__port.h"

int mkostemp(char *template, int flags)
{
    static unsigned next;
    size_t len = strlen(template);
    char *x = template + len, *p;
    unsigned n, tries;
    int e = errno, fd;

    if (len < 6 || memcmp(x - 6, "XXXXXX", 6) != 0 ||
        flags & ~(O_APPEND | O_CLOEXEC | O_SYNC | O_DSYNC | O_RSYNC)) {
        errno = EINVAL;
        return -1;
    }
    for (tries = 0; tries < TMP_MAX; tries++) {
        n = next++;
        for (p = x; p != x - 6; n /= 10)
            *--p = (char)('0' + n % 10);
        fd = _open(template, O_RDWR | O_CREAT | O_EXCL | (flags & O_APPEND), 0600);
        if (fd != -1) {
            errno = e;
            return fd;
        }
        if (errno != EEXIST && errno != EISDIR)
            break;
    }
    return -1;
}
