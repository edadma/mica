// The socket functions with no network (POSIX.1-2024 sys/socket.h's functions, docs/libc.md
// § Sockets). Each of the sixteen taking a socket, and sockatmark, on descriptor 0 (open, a file, not
// a socket), 5 (not open) and -1: its return and errno, which was 0 before — ENOTSOCK for the open
// one (sockatmark's page says ENOTTY) and EBADF for the others. Then socket and socketpair of every
// family and of none: -1 EAFNOSUPPORT. Last, what no call may have touched: the address length, the
// buffer, the option value and length, and socketpair's vector.
#include <sys/socket.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
static const char *en(void) {
    switch (errno) {
    case 0: return "0";
    case EBADF: return "EBADF";
    case ENOTSOCK: return "ENOTSOCK";
    case EAFNOSUPPORT: return "EAFNOSUPPORT";
    case ENOTTY: return "ENOTTY";
    }
    return "?";
}
static struct sockaddr sa;
static socklen_t len = 99, olen = 4;
static char buf[4] = "abc";
static int v = 7, sv[2] = { 5, 6 };
static struct msghdr m;
#define T(call) errno = 0; r = (long)(call); printf("%s %ld %s\n", #call, r, en())
static void all(int fd) {
    long r;
    printf("fd %d\n", fd);
    T(accept(fd, &sa, &len));
    T(accept4(fd, &sa, &len, SOCK_CLOEXEC));
    T(bind(fd, &sa, sizeof sa));
    T(connect(fd, &sa, sizeof sa));
    T(getpeername(fd, &sa, &len));
    T(getsockname(fd, &sa, &len));
    T(getsockopt(fd, SOL_SOCKET, SO_TYPE, &v, &olen));
    T(listen(fd, SOMAXCONN));
    T(recv(fd, buf, 4, 0));
    T(recvfrom(fd, buf, 4, MSG_PEEK, &sa, &len));
    T(recvmsg(fd, &m, 0));
    T(send(fd, buf, 4, MSG_NOSIGNAL));
    T(sendmsg(fd, &m, 0));
    T(sendto(fd, buf, 4, 0, &sa, sizeof sa));
    T(setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &v, sizeof v));
    T(shutdown(fd, SHUT_RDWR));
    T(sockatmark(fd));
}
int main(void) {
    long r;
    all(0); all(5); all(-1);
    T(socket(AF_INET, SOCK_STREAM, 0));
    T(socket(AF_INET6, SOCK_DGRAM, 0));
    T(socket(AF_UNIX, SOCK_STREAM | SOCK_NONBLOCK | SOCK_CLOEXEC | SOCK_CLOFORK, 0));
    T(socket(AF_UNSPEC, SOCK_RAW, 0));
    T(socket(77, SOCK_SEQPACKET, 0));
    T(socketpair(AF_UNIX, SOCK_STREAM, 0, sv));
    T(socketpair(AF_INET, SOCK_DGRAM, 0, sv));
    printf("%lu %lu %s %d %d %d\n", (unsigned long)len, (unsigned long)olen, buf, v, sv[0], sv[1]);
    return 0;
}
