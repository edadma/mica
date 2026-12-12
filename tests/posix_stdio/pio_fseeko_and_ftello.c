// fseeko and ftello are fseek and ftell with an off_t: from the start, the position and the end, the
// position answered as an off_t, and fseek's and ftell's failures — EINVAL for a position before the
// start or a whence that is none, ESPIPE for the console (POSIX.1-2024 fseeko, ftello).
#include "test.h"
#include "fd_prelude.h"
#include <errno.h>
static void e(long r, int want) { pd((int)r); pd(errno == want); errno = 0; }
int main(void) {
    FILE *f = fopen("f", "r");
    off_t o;
    errno = 0;
    pd(fseeko(f, (off_t)3, SEEK_SET)); o = ftello(f); pd(o == 3); pd(getc(f)); pd(ftello(f) == 4);
    pd(fseeko(f, (off_t)-1, SEEK_END)); pd(getc(f)); pd(ftello(f) == 8); pd(fseeko(f, (off_t)-2, SEEK_CUR));
    pd(ftello(f) == 6); pd(sizeof ftello(f) == sizeof(off_t)); pd(errno == 0); eol();
    e(fseeko(f, (off_t)-1, SEEK_SET), EINVAL); e(fseeko(f, 0, 9), EINVAL); pd(ftello(f) == 6);
    e(ftello(stdin), ESPIPE); e(fseeko(stdin, 0, SEEK_SET), ESPIPE); eol();
    fclose(f);
    return 0;
}
