// open answers the lowest fd not open; O_CREAT makes a missing file, and with O_EXCL refuses one that
// is there (EEXIST); without O_CREAT a missing file is ENOENT; O_TRUNC empties a file; O_APPEND
// writes at the end wherever the offset was moved, leaving it there; creat makes a file or empties
// one, open for writing alone; unlink removes a name, an fd open on it still reading the file, and a
// name removed is ENOENT to open and to unlink (POSIX.1-2024 open, creat, unlink).
#include "test.h"
#include "fd_prelude.h"
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
int main(void) {
    char b[8];
    int fd, fd2;
    errno = 0; pd(open("e", O_WRONLY | O_CREAT | O_EXCL, 0644)); pd(errno == EEXIST);
    errno = 0; pd(open("missing", O_RDONLY)); pd(errno == ENOENT); eol();
    fd = open("n", O_WRONLY | O_CREAT | O_EXCL, S_IRUSR | S_IWUSR); fd2 = open("e", O_RDWR | O_TRUNC);
    pd(fd); pd(fd2); pd(lseek(fd2, 0, SEEK_END)); pd(close(fd));
    fd = open("a", O_WRONLY | O_APPEND); pd(fd);
    pd(lseek(fd, 0, SEEK_SET)); pd(write(fd, "34", 2)); pd(lseek(fd, 0, SEEK_CUR)); pd(close(fd)); pd(close(fd2)); eol();
    fd = creat("c", 0644); pd(fd); pd(lseek(fd, 0, SEEK_END)); pd(write(fd, "C", 1));
    errno = 0; pd(read(fd, b, 1)); pd(errno == EBADF); pd(close(fd));
    fd = creat("d", S_IRWXU); pd(fd); pd(write(fd, "D", 1)); pd(close(fd)); eol();
    fd = open("a", O_RDONLY); pd(unlink("a")); pd(read(fd, b, 8)); bytes(b, 4); eol();
    pd(close(fd)); errno = 0; pd(open("a", O_RDONLY)); pd(errno == ENOENT);
    errno = 0; pd(unlink("a")); pd(errno == ENOENT); eol();
    return 0;
}
