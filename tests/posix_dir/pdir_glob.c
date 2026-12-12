// glob over directories that read (dir_prelude.h's tree: a.c, b.c, .hid, the directories d (x.c, y)
// and e (x.c), a file named f*, l a link to nothing and k a link to d). A pattern component matches
// the entries of its directory, never a leading period unless it has one, and the names come sorted
// unless GLOB_NOSORT; GLOB_MARK ends a directory's name, and a link's to one, in a slash; a pattern
// ending in a slash matches directories alone; a component without a pattern character is only asked
// for, a link to nothing being there; a backslash makes a pattern character itself unless
// GLOB_NOESCAPE; nothing matched is GLOB_NOMATCH, 3, or the pattern as written under GLOB_NOCHECK. A
// file where a directory is wanted, and a missing name, are no failure; a directory that cannot be
// opened (EACCES, 13) or read (EIO, 5) is passed over, told to the error function with its path, and
// ends the call with GLOB_ABORTED, 2, where that answers non-zero or under GLOB_ERR, the names found
// until then left. GLOB_DOOFFS leaves gl_offs null pointers first and GLOB_APPEND adds a call's
// names, sorted among themselves, after the earlier ones. With the heap full it is GLOB_NOSPACE, 1.
// errno is as it was, 7, and no descriptor is left open. Each line: the answer, errno, the count,
// the names.
#include <errno.h>
#include <glob.h>
#include <stdlib.h>
#include "test.h"
static const char *const fs[] = { "a.c", "b.c", ".hid", "d/", "d/x.c", "d/y", "e/", "e/x.c", "f*", "l@", "k@d", 0 };
#include "dir_prelude.h"
static int go_on(const char *path, int e) { ps(path); putchar(' '); pd(e); eol(); return 0; }
static int stop(const char *path, int e) { go_on(path, e); return 1; }
static void g(const char *pattern, int flags, int (*errfunc)(const char *, int)) {
    glob_t gl;
    size_t i;
    int r;

    errno = 7; r = glob(pattern, flags, errfunc, &gl);
    pd(r); pd(errno); pu((uint16_t)gl.gl_pathc);
    for (i = 0; i < gl.gl_pathc; i++) { ps(gl.gl_pathv[i]); putchar(' '); }
    eol();
    globfree(&gl);
}
int main(void) {
    glob_t gl;
    size_t i;

    g("*.c", 0, 0); g("*", 0, 0); g("*", GLOB_NOSORT, 0); g("*", GLOB_MARK, 0); g(".*", 0, 0);
    g("*/x.c", 0, 0); g("*/*", 0, 0); g("d/*", 0, 0); g("*/", 0, 0); g("*/", GLOB_MARK, 0);
    g("d/", 0, 0); g("d", GLOB_MARK, 0); g("a.c/", 0, 0);
    g("f\\*", 0, 0); g("f\\*", GLOB_NOESCAPE, 0); g("[ab].c", 0, 0); g("?.c", 0, 0); g("[f]\\*", 0, 0);
    g("nomatch*", 0, 0); g("nomatch*", GLOB_NOCHECK, 0); g("no\\match", GLOB_NOCHECK, 0);
    g("l", 0, 0); g("missing", 0, 0); g("./*.c", 0, 0); g("", 0, 0);

    fs_deny = "d/";
    g("d/*", 0, 0); g("d/*", GLOB_ERR, 0); g("d/*", 0, go_on); g("d/*", 0, stop); g("*/*", 0, go_on); g("*/*", GLOB_ERR, 0);
    fs_deny = 0;
    fs_fail = 2; g("*", 0, 0); g("*", GLOB_ERR, 0);
    fs_fail = 4; g("*.c", GLOB_ERR, 0); g("*.c", 0, go_on);
    fs_fail = -1;

    gl.gl_offs = 2;
    glob("d/*", GLOB_DOOFFS, 0, &gl); glob("*.c", GLOB_DOOFFS | GLOB_APPEND, 0, &gl);
    pu((uint16_t)gl.gl_pathc); pu(gl.gl_pathv[0] == 0); pu(gl.gl_pathv[1] == 0);
    for (i = 0; i < gl.gl_pathc; i++) { ps(gl.gl_pathv[2 + i]); putchar(' '); }
    pu(gl.gl_pathv[2 + gl.gl_pathc] == 0); eol();
    pd(glob("zz*", GLOB_DOOFFS | GLOB_APPEND, 0, &gl)); pu((uint16_t)gl.gl_pathc); eol();
    globfree(&gl); globfree(&gl);

    while (malloc(16)) ;
    g("*.c", 0, 0);
    pd(fs_open); eol();
    return 0;
}
