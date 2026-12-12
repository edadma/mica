// realpath makes a path absolute and plain — no ".", no "..", no repeated or trailing slash — and
// answers it only where the file is there, in the caller's buffer or with a null one in bytes from
// malloc, errno left as it was, 7. The program supplies stat and getcwd, as a port does, so the
// tree is known: / and /d are directories told the core's way (EISDIR, 21), /r a directory a status
// tells, /f and /d/x files, nothing else there. ".." at the root stays at the root; ".." after a
// file, and a name ending in a slash or "." that is a file, are ENOTDIR, 20; ".." after a missing name
// and a missing file are stat's ENOENT, 2, as is the empty name; a null name is EINVAL, 22. A
// relative name starts from getcwd's answer (/d, then /), and where getcwd fails that is its error
// (here 13). A result of PATH_MAX - 1 characters fits, however long the name given (then missing,
// 2); one more is ENAMETOOLONG, 36, absolute or from the working directory. With the heap full a null
// buffer is ENOMEM, 12, and a given one still serves. Each line: the path or N, then errno; for the
// long names whether a path was answered, then errno.
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include "test.h"
#include "fd_prelude.h"
static const char *cwd = "/d";
static char out[PATH_MAX], big[PATH_MAX + 8];
int stat(const char *restrict path, struct stat *restrict s) {
    if (!strcmp(path, "/") || !strcmp(path, "/d")) { errno = EISDIR; return -1; }
    if (!strcmp(path, "/f") || !strcmp(path, "/d/x")) { memset(s, 0, sizeof *s); s->st_mode = S_IFREG | 0644; return 0; }
    if (!strcmp(path, "/r")) { memset(s, 0, sizeof *s); s->st_mode = S_IFDIR | 0755; return 0; }
    errno = ENOENT;
    return -1;
}
char *getcwd(char *buf, size_t size) {
    if (!cwd || strlen(cwd) >= size) { errno = EACCES; return 0; }
    return strcpy(buf, cwd);
}
static void show(const char *p) { int e = errno; if (p) ps(p); else ps("N"); putchar(' '); pd(e); eol(); }
static void rp(const char *name) { errno = 7; show(realpath(name, out)); }
static void lng(const char *prefix, int count) {
    char *p;
    int e;
    strcpy(big, prefix); memset(big + strlen(prefix), 'a', count); big[strlen(prefix) + count] = '\0';
    errno = 7; p = realpath(big, out); e = errno; pd(p != 0); pd(e); eol();
}
int main(void) {
    char *p;

    rp("/f"); rp("//f"); rp("/./f"); rp("/d/x"); rp("//d//.//x"); rp("/d/../f"); rp("/../f"); rp("/d/../../d/./x");
    rp("/"); rp("//"); rp("/."); rp("/.."); rp("/d"); rp("/d/"); rp("/d/."); rp("/d/..");
    rp("/r"); rp("/r/"); rp("/r/."); rp("/r/../f");
    rp("/d/x/.."); rp("/f/../f"); rp("/f/"); rp("/f/."); rp("/d/x/");
    rp("/missing"); rp("/d/missing"); rp("/missing/../f"); rp("/f/x");
    rp(""); errno = 7; show(realpath(0, out));
    rp("x"); rp("./x"); rp("../f"); rp("."); rp(".."); rp("../.."); rp("missing"); rp("x/");
    cwd = "/"; rp("f"); rp("d/x"); rp(".");
    cwd = 0; rp("f"); rp("/f");
    errno = 7; p = realpath("/d/./x", 0); show(p); free(p);
    errno = 7; p = realpath("/missing", 0); show(p);
    errno = 7; p = realpath("f", 0); show(p);
    lng("/", PATH_MAX - 2); lng("/", PATH_MAX - 1); lng("/./", PATH_MAX - 2); lng("/./", PATH_MAX - 1);
    cwd = "/d"; lng("", PATH_MAX - 4); lng("", PATH_MAX - 3);
    while (malloc(64)) ;
    errno = 7; show(realpath("/f", 0));
    rp("/f");
    return 0;
}
