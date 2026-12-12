// Over the core's own posix_getdents no descriptor is a directory's: it answers -1 with ENOTDIR, 20,
// for an open one (the standard output, a file) and EBADF, 9, for one that is not, and fdopendir the
// same with a null pointer. opendir opens nothing — a directory, a file, a missing name — and scandir
// answers -1, its list untouched. What needs no directory read still works: glob finds a name without
// a pattern character by its status (a file, a directory, which GLOB_MARK ends in a slash, a path
// through one), answers GLOB_NOMATCH, 3, for a missing one and the pattern under GLOB_NOCHECK; a
// pattern character matches nothing, and the directory that could not be read is GLOB_ABORTED, 2,
// under GLOB_ERR. nftw visits a file (FTW_F, 0, with the offset of its name and level 0) and reports a
// directory FTW_DNR, 2, once, with or without FTW_DEPTH, its status saying only that it is one; a
// missing path is -1 with ENOENT, 2, and FTW_CHDIR -1 with getcwd's ENOSYS, 38. Each glob line: the
// answer, the count, the names. Each nftw line: the path, the type, base, level, whether the status
// is a directory's; then the answer, and errno where it is -1.
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <ftw.h>
#include <glob.h>
#include <unistd.h>
#include "test.h"
static void eol(void) { putchar('.'); nl(); }
static int seen(const char *p, const struct stat *st, int type, struct FTW *f) {
    ps(p); putchar(' '); pd(type); pd(f->base); pd(f->level); pd(S_ISDIR(st->st_mode)); eol();
    return 0;
}
static void g(const char *pattern, int flags) {
    glob_t gl;
    size_t i;
    int r = glob(pattern, flags, 0, &gl);

    pd(r); pu(gl.gl_pathc);
    for (i = 0; i < gl.gl_pathc; i++) { ps(gl.gl_pathv[i]); putchar(' '); }
    eol();
    globfree(&gl);
}
static void w(const char *path, int flags) {
    int r;

    errno = 7; r = nftw(path, seen, 4, flags); pd(r);
    if (r == -1) pd(errno);
    eol();
}
int main(void) {
    char buf[64];
    struct dirent **list = (struct dirent **)buf;
    int fd;

    errno = 7; pd(posix_getdents(1, buf, sizeof buf, 0)); pd(errno); eol();
    fd = open("f", O_RDONLY);
    errno = 7; pd(posix_getdents(fd, buf, sizeof buf, 0)); pd(errno); eol();
    errno = 7; pu(fdopendir(fd) != 0); pd(errno); eol();
    close(fd);
    errno = 7; pd(posix_getdents(fd, buf, sizeof buf, 0)); pd(errno); eol();
    errno = 7; pu(fdopendir(fd) != 0); pd(errno); eol();
    pu(opendir("d") != 0); pu(opendir("f") != 0); pu(opendir("missing") != 0); eol();
    pd(scandir("d", &list, 0, alphasort)); pu(list == (struct dirent **)buf); eol();
    g("f", 0); g("d", 0); g("d", GLOB_MARK); g("d/x", 0); g("missing", 0); g("missing", GLOB_NOCHECK);
    g("*", 0); g("*", GLOB_ERR); g("*", GLOB_NOCHECK);
    w("f", 0); w("d/x", 0); w("d", 0); w("d", FTW_DEPTH); w("missing", 0); w("f", FTW_CHDIR); w("f", FTW_PHYS);
    return 0;
}
