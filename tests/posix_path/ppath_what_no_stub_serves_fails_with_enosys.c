// The working directory, links, ownership, modes, directories, FIFOs, special files, file times and
// file-system status have no stub: each function answers -1 (getcwd and mkdtemp a null pointer) with
// errno ENOSYS, 38 (POSIX.1-2024 XSH 2.3: "Functionality not supported"), for a file that is there, one
// that is not, and a descriptor open or not alike, and writes nothing where it was given a buffer.
// Each line: the function, its answer, errno (set to 7 before each call), and for the three with a
// buffer whether it is untouched.
#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <sys/time.h>
#include "test.h"
#include "fd_prelude.h"
#define T(name, call) do { errno = 7; r = (call); ps(name " "); pd(r); pd(errno); eol(); } while (0)
static int same(const void *p, size_t n) { const unsigned char *b = p; size_t i; for (i = 0; i < n; i++) if (b[i] != 0x5A) return 0; return 1; }
int main(void) {
    int r;
    char buf[16], tmpl[] = "tXXXXXX";
    struct statvfs v;
    struct timespec ts[2] = {{0, UTIME_NOW}, {0, UTIME_OMIT}};
    struct timeval tv[2] = {{1, 2}, {3, 4}};
    char *p;

    T("chdir", chdir("d")); T("chdir", chdir("/")); T("fchdir", fchdir(0)); T("fchdir", fchdir(-1));
    memset(buf, 0x5A, sizeof buf);
    errno = 7; p = getcwd(buf, sizeof buf); ps("getcwd "); pd(p != 0); pd(errno); pd(same(buf, sizeof buf)); eol();
    errno = 7; p = getcwd(buf, 0); ps("getcwd "); pd(p != 0); pd(errno); pd(same(buf, sizeof buf)); eol();
    T("link", link("f", "g")); T("linkat", linkat(AT_FDCWD, "f", AT_FDCWD, "g", AT_SYMLINK_FOLLOW));
    T("symlink", symlink("f", "g")); T("symlinkat", symlinkat("f", AT_FDCWD, "g"));
    T("rmdir", rmdir("d")); T("rmdir", rmdir("missing"));
    T("chown", chown("f", 0, 0)); T("fchown", fchown(1, 0, 0)); T("lchown", lchown("f", 0, 0));
    T("fchownat", fchownat(AT_FDCWD, "f", 0, 0, AT_SYMLINK_NOFOLLOW));
    T("chmod", chmod("f", S_IRUSR)); T("fchmod", fchmod(1, S_IRUSR)); T("fchmodat", fchmodat(AT_FDCWD, "f", S_IRUSR, 0));
    T("mkdir", mkdir("n", S_IRWXU)); T("mkdirat", mkdirat(AT_FDCWD, "n", S_IRWXU));
    T("mkfifo", mkfifo("n", S_IRUSR)); T("mkfifoat", mkfifoat(AT_FDCWD, "n", S_IRUSR));
    T("mknod", mknod("n", S_IFIFO | S_IRUSR, 0)); T("mknodat", mknodat(AT_FDCWD, "n", S_IFIFO | S_IRUSR, 0));
    T("utimensat", utimensat(AT_FDCWD, "f", ts, 0)); T("utimensat", utimensat(AT_FDCWD, "f", 0, 0));
    T("futimens", futimens(1, ts)); T("futimens", futimens(1, 0));
    T("utimes", utimes("f", tv)); T("utimes", utimes("f", 0));
    memset(&v, 0x5A, sizeof v);
    errno = 7; r = statvfs("f", &v); ps("statvfs "); pd(r); pd(errno); pd(same(&v, sizeof v)); eol();
    errno = 7; r = fstatvfs(1, &v); ps("fstatvfs "); pd(r); pd(errno); pd(same(&v, sizeof v)); eol();
    errno = 7; p = mkdtemp(tmpl); ps("mkdtemp "); pd(p != 0); pd(errno); ps(tmpl); eol();
    return 0;
}
