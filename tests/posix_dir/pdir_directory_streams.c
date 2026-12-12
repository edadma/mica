// A directory stream over a posix_getdents that reads (dir_prelude.h's tree: b, a, the directory d
// holding x, c and the link l). opendir opens with O_RDONLY | O_DIRECTORY | O_CLOEXEC and dirfd
// answers the descriptor, 40. readdir answers "." and ".." and each name with its serial number, in
// the directory's order, across the buffer's refills, then a null pointer with errno as it was, 7,
// and again. telldir counts the entries read; seekdir goes back to one, forward to one, and past the
// end to the end; rewinddir starts again. readdir_r copies to the caller's entry and answers 0, a
// null result at the end, or the error number (EIO, 5) with errno left alone, where readdir sets it.
// closedir closes the descriptor. opendir of a missing name is ENOENT, 2, of a file ENOTDIR, 20, of
// a directory open refuses that error, 13, no descriptor left open; fdopendir of a file's descriptor
// is ENOTDIR and leaves it open, of a directory's reads it, closedir then closing it, of one not open
// EBADF, 9. scandir answers every entry, or those its function chooses, sorted by alphasort where
// asked, and -1 with the error of a missing directory, a file or a failed read; alphasort orders two
// entries by name. With the heap full opendir and scandir are ENOMEM, 12, the descriptor closed. The
// last number of each scandir line is the descriptors left open.
#include <dirent.h>
#include <errno.h>
#include <stdlib.h>
#include "test.h"
static const char *const fs[] = { "b", "a", "d/", "d/x", "c", "l@", 0 };
#include "dir_prelude.h"
static void all(DIR *d) {
    struct dirent *e;

    errno = 7;
    while ((e = readdir(d))) { ps(e->d_name); putchar(' '); pu((uint16_t)e->d_ino); }
    pd(errno); eol();
}
static int only(const struct dirent *e) { return e->d_name[0] != '.'; }
static void list(const char *dir, int (*sel)(const struct dirent *), int (*cmp)(const struct dirent **, const struct dirent **)) {
    struct dirent **v = 0;
    int n, i;

    errno = 7; n = scandir(dir, &v, sel, cmp); pd(n); pd(errno);
    for (i = 0; i < n; i++) { ps(v[i]->d_name); putchar(' '); free(v[i]); }
    if (n >= 0) free(v);
    pd(fs_open); eol();
}
static struct dirent ent, x, y;
int main(void) {
    const struct dirent *px = &x, *py = &y;
    struct dirent *res, *e;
    DIR *d;
    long at;
    int fd, r;

    d = opendir("."); pu(d != 0); pu(fs_oflag == (O_RDONLY | O_DIRECTORY | O_CLOEXEC)); pd(dirfd(d)); pd(fs_open); eol();
    all(d);
    all(d);
    rewinddir(d); readdir(d); readdir(d); e = readdir(d); ps(e->d_name); putchar(' '); at = telldir(d); pd((int16_t)at); eol();
    all(d);
    seekdir(d, at); all(d);
    seekdir(d, 1); e = readdir(d); ps(e->d_name); putchar(' '); pd((int16_t)telldir(d));
    seekdir(d, 6); e = readdir(d); ps(e->d_name); putchar(' '); eol();
    seekdir(d, 99); pu(readdir(d) == 0); pd((int16_t)telldir(d)); eol();
    rewinddir(d); errno = 7; r = readdir_r(d, &ent, &res); pd(r); pu(res == &ent); ps(ent.d_name); putchar(' '); pd(errno); eol();
    seekdir(d, 7); r = readdir_r(d, &ent, &res); pd(r); pu(res == 0); pd(errno); eol();
    fs_fail = 1;
    errno = 7; r = readdir_r(d, &ent, &res); pd(r); pu(res == 0); pd(errno); eol();
    errno = 7; pu(readdir(d) == 0); pd(errno); eol();
    fs_fail = -1;
    errno = 7; pd(closedir(d)); pd(errno); pd(fs_open); eol();

    errno = 7; pu(opendir("missing") != 0); pd(errno);
    errno = 7; pu(opendir("a") != 0); pd(errno);
    fs_deny = "d"; errno = 7; pu(opendir("d") != 0); pd(errno); fs_deny = 0;
    pd(fs_open); eol();
    fd = open("a", O_RDONLY); errno = 7; pu(fdopendir(fd) != 0); pd(errno); pd(fs_open); eol(); close(fd);
    fd = open("d", O_RDONLY); d = fdopendir(fd); pu(d != 0); pu(dirfd(d) == fd); all(d);
    pd(closedir(d)); pd(close(fd)); pd(fs_open); eol();
    errno = 7; pu(fdopendir(47) != 0); pd(errno); eol();

    list(".", 0, 0); list(".", only, alphasort); list("d", only, 0); list("missing", 0, 0); list("a", 0, 0);
    fs_fail = 2; list(".", 0, 0); fs_fail = -1;
    strcpy(x.d_name, "a"); strcpy(y.d_name, "b");
    sg(alphasort(&px, &py)); sg(alphasort(&py, &px)); sg(alphasort(&px, &px)); eol();

    while (malloc(64)) ;
    errno = 7; pu(opendir(".") != 0); pd(errno); pd(fs_open); eol();
    list(".", 0, 0);
    return 0;
}
