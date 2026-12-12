// struct timeval is utmpx.h's and sys/time.h's, and struct iovec sys/socket.h's and sys/uio.h's: a
// program including both headers of a pair, in the other order, has each structure once, the same
// type in both (POSIX.1-2024 utmpx.h, sys/time.h, sys/socket.h, sys/uio.h).
#include <sys/uio.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <utmpx.h>
#include <stdio.h>
int main(void) {
    struct utmpx u;
    struct timeval t = { 5, 6 }, pair[2];
    struct msghdr m;
    struct iovec v = { &t, sizeof t };
    u.ut_tv = t; m.msg_iov = &v; pair[0] = pair[1] = u.ut_tv;
    printf("%d %d %d\n", (int)pair[1].tv_sec, (int)u.ut_tv.tv_usec, m.msg_iov->iov_len == sizeof(struct timeval));
    printf("%d %d\n", sizeof u.ut_tv == sizeof t, sizeof *m.msg_iov == sizeof v);
    return 0;
}
