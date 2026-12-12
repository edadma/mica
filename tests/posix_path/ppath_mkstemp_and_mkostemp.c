// mkstemp writes a count in six decimal digits over a template's trailing XXXXXX, 000000 on, and
// makes and opens the file of that name for reading and writing, answering its descriptor with errno
// left as it was, 7: what is written can be read back. A name a file holds (000001) is passed over,
// and one a directory holds (000009).
// The count carries on from call to call, whatever comes before the six characters, a directory
// among it. A template that does not end in XXXXXX — five of them, something after them, lower case,
// empty — is EINVAL, 22, and left as it was. A directory that is not there is the open's ENOENT, 2,
// the name tried left in the template. mkostemp's O_APPEND makes every write go to the end; O_CLOEXEC
// and the three synchronizing flags are taken and change nothing; any other flag is EINVAL. Each
// line: the answer, errno, the template after. The .after files are the files made.
#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "test.h"
#include "fd_prelude.h"
static char t[24];
static int mk(const char *tmpl) { int fd; strcpy(t, tmpl); errno = 7; fd = mkstemp(t); pd(fd); pd(errno); ps(t); eol(); return fd; }
static int mko(const char *tmpl, int flags) { int fd; strcpy(t, tmpl); errno = 7; fd = mkostemp(t, flags); pd(fd); pd(errno); ps(t); eol(); return fd; }
int main(void) {
    char b[4];
    int fd;

    fd = mk("XXXXXX");
    pd((int)write(fd, "hi", 2)); pd((int)lseek(fd, 0, SEEK_SET)); pd((int)read(fd, b, 4)); putchar(b[0]); putchar(b[1]); eol();
    close(fd);
    close(mk("XXXXXX"));
    close(mk("aXXXXXX"));
    close(mk("d/XXXXXX"));
    mk("XXXXX"); mk("XXXXXXa"); mk("xxxxxx"); mk("aXXXXX"); mk("");
    mk("nodir/XXXXXX");
    fd = mko("XXXXXX", O_APPEND);
    pd((int)write(fd, "ab", 2)); pd((int)lseek(fd, 0, SEEK_SET)); pd((int)write(fd, "c", 1)); eol();
    close(fd);
    close(mko("XXXXXX", O_CLOEXEC | O_SYNC | O_DSYNC | O_RSYNC));
    mko("XXXXXX", O_TRUNC); mko("XXXXXX", O_APPEND | O_CREAT); mko("XXXXXX", O_RDWR); mko("XXXXX", O_APPEND);
    close(mko("XXXXXX", 0));
    close(mk("XXXXXX"));
    return 0;
}
