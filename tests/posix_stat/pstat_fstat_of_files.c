// fstat of a file open for reading, for writing and for appending: a regular file, mode 0100644, its
// size its bytes now and its blocks the 512-byte blocks they fill (0 for an empty file, 1 for 5 and
// for 512 bytes, 2 for 513), its other members the fixed values (docs/libc.md § File status). The
// offset is where it was, at the start, in the middle, at the end, past the end and after writes, and
// errno is left as it was, 7. Each line: fstat's answer, errno, the offset after it, the status.
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include "test.h"
#include "tm_prelude.h"
#include "fd_prelude.h"
#include "stat_prelude.h"
static void st(int fd) { struct stat s; fill(&s); errno = 7; pd(fstat(fd, &s)); pd(errno); pll(lseek(fd, 0, SEEK_CUR)); pst(&s); eol(); }
int main(void) {
    char b[512];
    int fd;
    memset(b, 'x', sizeof b);
    fd = open("f", O_RDONLY);
    st(fd);
    read(fd, b, 2); st(fd);
    lseek(fd, 0, SEEK_END); st(fd);
    lseek(fd, 10, SEEK_SET); st(fd);
    close(fd);
    fd = open("empty", O_RDONLY); st(fd); close(fd);
    fd = open("w", O_WRONLY | O_CREAT | O_TRUNC, 0600); st(fd);
    write(fd, b, 512); st(fd);
    write(fd, b, 1); st(fd);
    lseek(fd, 100, SEEK_SET); st(fd);
    close(fd); unlink("w");
    fd = open("f", O_WRONLY | O_APPEND); st(fd);
    write(fd, "abc", 3); st(fd);
    close(fd);
    return 0;
}
