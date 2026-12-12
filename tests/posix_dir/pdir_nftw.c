// nftw over directories that read (dir_prelude.h's tree: f; the directory d holding x, the directory
// s (y) and up, a link to the working directory; the empty directory e; l, a link to nothing; k, a
// link to f). The walk reports a directory (FTW_D, 1) before its files in the directory's order,
// never "." or "..", each with the offset of its name and its level. Without FTW_PHYS a link is the
// file it names (k: FTW_F, 0), FTW_SLN, 6, where it names none, and a directory the walk is already
// beneath (up) is passed over; with it a link is FTW_SL, 4. FTW_DEPTH reports a directory after its
// files (FTW_DP, 5). A file is walked alone; trailing slashes are dropped; a missing path is -1 with
// ENOENT, 2, an fd_limit of 0 EINVAL, 22, a path of PATH_MAX characters ENAMETOOLONG, 36. The
// function's non-zero answer (9) ends the walk and is nftw's. A directory that cannot be opened is
// FTW_DNR, 2, reported once and not entered; a file whose status is refused FTW_NS, 3; a directory
// whose read fails ends the walk with -1 and the error (EIO, 5) before it is reported. FTW_MOUNT
// passes over what lies on another device (s); FTW_XDEV reports such a directory and stays out of it.
// FTW_CHDIR, over the program's getcwd and chdir, goes to the directory holding each file before
// reporting it, asks each status by the name alone, and goes back at the end; where getcwd fails so
// does the walk. With the heap full a directory is -1 with ENOMEM, 12, and a file still walked. Each
// file's line: the path, the type, base, level. Each walk ends with its answer, errno where that is
// -1, and the descriptors left open.
#include <errno.h>
#include <ftw.h>
#include <limits.h>
#include <stdlib.h>
#include "test.h"
static const char *const fs[] = { "f", "d/", "d/x", "d/s/", "d/s/y", "d/up@.", "e/", "l@", "k@f", 0 };
#include "dir_prelude.h"
static const char *halt;
static int lost;
static char big[PATH_MAX + 1];
char *getcwd(char *buf, size_t size) {
    if (lost || size < 3) { errno = EACCES; return 0; }
    return strcpy(buf, "/r");
}
int chdir(const char *path) {
    ps("cd "); ps(path); putchar(' '); eol();
    if (path[0] == '/') { fs_cwd[0] = '\0'; return 0; }
    if (!fs_is_dir(fs_at(path, 1))) { errno = ENOTDIR; return -1; }
    strcpy(fs_cwd, path); strcat(fs_cwd, "/");
    return 0;
}
static int seen(const char *p, const struct stat *st, int type, struct FTW *f) {
    (void)st;
    ps(p); putchar(' '); pd(type); pd(f->base); pd(f->level); eol();
    return halt && !strcmp(p, halt) ? 9 : 0;
}
static void w(const char *path, int flags) {
    int r;

    errno = 7; r = nftw(path, seen, 3, flags); pd(r);
    if (r == -1) pd(errno);
    pd(fs_open); eol();
}
int main(void) {
    w(".", 0); w(".", FTW_PHYS); w("d", FTW_DEPTH | FTW_PHYS);
    w("f", 0); w("d/x", 0); w("d/s/", 0); w("missing", 0);
    errno = 7; pd(nftw("f", seen, 0, 0)); pd(errno); eol();
    memset(big, 'a', PATH_MAX); w(big, 0);
    halt = "./d/x"; w(".", 0); halt = 0;
    fs_deny = "d/s"; w("d", FTW_PHYS); w("d", FTW_PHYS | FTW_DEPTH); fs_deny = 0;
    fs_hide = "d/x"; w("d", FTW_PHYS); fs_hide = 0;
    fs_fail = 2; w("d", FTW_PHYS); fs_fail = -1;
    fs_far = "d/s"; w("d", FTW_PHYS | FTW_MOUNT); w("d", FTW_PHYS | FTW_XDEV); w("d", FTW_PHYS | FTW_XDEV | FTW_DEPTH); fs_far = 0;
    w("d", FTW_CHDIR | FTW_PHYS); w("d/s", FTW_CHDIR | FTW_DEPTH | FTW_PHYS);
    lost = 1; w("f", FTW_CHDIR); lost = 0;
    while (malloc(16)) ;
    w("d", FTW_PHYS); w("f", 0);
    return 0;
}
