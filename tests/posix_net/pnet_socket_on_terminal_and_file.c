// The socket functions on a terminal (stdin here) and on an opened file, neither a socket (docs/libc.md
// § Sockets): ENOTSOCK, and sockatmark ENOTTY — with errno EBADF before each call, which must not be
// taken for the descriptor's own answer. After the file is closed its descriptor answers EBADF.
#include <sys/socket.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
static const char *en(void) {
    return errno == EBADF ? "EBADF" : errno == ENOTSOCK ? "ENOTSOCK" : errno == ENOTTY ? "ENOTTY" : "?";
}
static void two(const char *what, int fd) {
    int r;
    errno = EBADF; r = listen(fd, 1); printf("%s listen %d %s\n", what, r, en());
    errno = EBADF; r = shutdown(fd, SHUT_RD); printf("%s shutdown %d %s\n", what, r, en());
    errno = EBADF; r = sockatmark(fd); printf("%s sockatmark %d %s\n", what, r, en());
}
int main(void) {
    int fd;
    printf("%d\n", isatty(0));
    two("terminal", 0);
    fd = open("f", O_RDONLY);
    printf("%d\n", fd >= 0);
    two("file", fd);
    close(fd);
    two("closed", fd);
    return 0;
}
