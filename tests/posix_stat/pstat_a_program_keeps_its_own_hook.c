// A program (or a port) defining its own __yalibc_fstat, the file status hook (README.md § Porting),
// keeps it: fstat calls it once with the fd and the caller's buffer, whatever the fd, and answers 0
// with what it wrote and errno as it was, or -1 with errno its error number; stat and lstat open the
// file, call it with the fd they opened, and close it (the next open answers 3), and a file they
// cannot open never reaches it. Each line: the answer, errno, the calls, the fd and whether the buffer
// was the caller's, then the status or whether the buffer is untouched.
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include "test.h"
#include "tm_prelude.h"
#include "fd_prelude.h"
#include "stat_prelude.h"
static int called, says, got_fd;
static struct stat *got_buf;
int __yalibc_fstat(int fd, struct stat *st) {
    called++; got_fd = fd; got_buf = st;
    if (says) return says;
    memset(st, 0, sizeof *st);
    st->st_ino = 42; st->st_mode = S_IFDIR | 0755; st->st_nlink = 2; st->st_size = 4096;
    return 0;
}
static void show(int r, struct stat *s) {
    pd(r); pd(errno); pd(called); pd(got_fd); pd(got_buf == s);
    if (r == 0) pst(s); else pd(untouched(s));
    eol();
}
static void fs(int fd) { struct stat s; fill(&s); errno = 7; called = 0; got_fd = -9; got_buf = NULL; show(fstat(fd, &s), &s); }
static void st(const char *path, int l) {
    struct stat s; int fd;
    fill(&s); errno = 7; called = 0; got_fd = -9; got_buf = NULL;
    show(l ? lstat(path, &s) : stat(path, &s), &s);
    fd = open("f", O_RDONLY); pd(fd); close(fd); eol();
}
int main(void) {
    fs(1); fs(-1); fs(100);
    st("f", 0); st("f", 1);
    st("missing", 0);
    says = EIO;
    fs(1);
    st("f", 0); st("f", 1);
    return 0;
}
