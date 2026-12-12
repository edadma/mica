// sys/socket.h's types and macros (POSIX.1-2024 sys/socket.h, docs/libc.md § Sockets): every macro's
// value; msghdr's, cmsghdr's, linger's and iovec's members by name and type; then the ancillary-data
// macros, each line 1 where it holds — CMSG_DATA just past the header, CMSG_LEN and CMSG_SPACE
// (constant expressions: one sizes an array) growing with the data and CMSG_SPACE a multiple of
// size_t's size, CMSG_FIRSTHDR null for a control length of 0 and of one less than a header,
// CMSG_NXTHDR stepping from the first object to the second and to null, giving the first for a null
// object, and null where the first's length is 0, runs past the buffer, or leaves less than a header.
#include <sys/socket.h>
#include <stdio.h>
#include <string.h>
#define V(n) printf("%s %ld\n", #n, (long)(n))
static union { struct cmsghdr h; unsigned char b[64]; } ctl;
static unsigned char room[CMSG_SPACE(sizeof(int))];
int main(void) {
    struct msghdr m;
    struct cmsghdr *c, *d;
    struct linger l;
    struct iovec io;
    int x = 12345, y = 0;
    socklen_t one = CMSG_SPACE(sizeof(int)), hdr = sizeof(struct cmsghdr);
    V(SOCK_STREAM); V(SOCK_DGRAM); V(SOCK_RAW); V(SOCK_SEQPACKET);
    V(SOCK_NONBLOCK); V(SOCK_CLOEXEC); V(SOCK_CLOFORK);
    V(SOL_SOCKET); V(SCM_RIGHTS); V(SOMAXCONN);
    V(SO_ACCEPTCONN); V(SO_BROADCAST); V(SO_DEBUG); V(SO_DOMAIN); V(SO_DONTROUTE); V(SO_ERROR);
    V(SO_KEEPALIVE); V(SO_LINGER); V(SO_OOBINLINE); V(SO_PROTOCOL); V(SO_RCVBUF); V(SO_RCVLOWAT);
    V(SO_RCVTIMEO); V(SO_REUSEADDR); V(SO_SNDBUF); V(SO_SNDLOWAT); V(SO_SNDTIMEO); V(SO_TYPE);
    V(MSG_CMSG_CLOEXEC); V(MSG_CMSG_CLOFORK); V(MSG_CTRUNC); V(MSG_DONTROUTE); V(MSG_EOR); V(MSG_OOB);
    V(MSG_NOSIGNAL); V(MSG_PEEK); V(MSG_TRUNC); V(MSG_WAITALL);
    V(SHUT_RD); V(SHUT_WR); V(SHUT_RDWR);

    l.l_onoff = 1; l.l_linger = 2;
    io.iov_base = &x; io.iov_len = sizeof x;
    m.msg_name = &l; m.msg_namelen = (socklen_t)sizeof l; m.msg_iov = &io; m.msg_iovlen = 1;
    m.msg_control = ctl.b; m.msg_controllen = 0; m.msg_flags = MSG_EOR;
    printf("%d %d %d %d %d\n", l.l_onoff + l.l_linger, (int)(m.msg_iov->iov_len == sizeof(int)),
           m.msg_iovlen, m.msg_flags, (int)m.msg_namelen == (int)sizeof l);

    c = &ctl.h;
    printf("%d\n", CMSG_DATA(c) - (unsigned char *)c == (long)CMSG_LEN(0));
    printf("%d\n", CMSG_LEN(5) == CMSG_LEN(0) + 5 && CMSG_LEN(0) >= hdr);
    printf("%d\n", CMSG_SPACE(5) >= CMSG_LEN(5) && CMSG_SPACE(5) % sizeof(size_t) == 0
                   && CMSG_SPACE(0) == CMSG_LEN(0));
    printf("%d\n", sizeof room == one && one >= CMSG_LEN(sizeof(int)));
    printf("%d\n", CMSG_FIRSTHDR(&m) == NULL);
    m.msg_controllen = hdr - 1;
    printf("%d\n", CMSG_FIRSTHDR(&m) == NULL);
    m.msg_controllen = hdr;
    printf("%d\n", CMSG_FIRSTHDR(&m) == c);

    memset(&ctl, 0, sizeof ctl);
    c->cmsg_len = CMSG_LEN(sizeof(int)); c->cmsg_level = SOL_SOCKET; c->cmsg_type = SCM_RIGHTS;
    memcpy(CMSG_DATA(c), &x, sizeof x);
    d = (struct cmsghdr *)(void *)(ctl.b + one);
    d->cmsg_len = CMSG_LEN(1); d->cmsg_level = SOL_SOCKET; d->cmsg_type = 9;
    m.msg_controllen = one + CMSG_SPACE(1);
    memcpy(&y, CMSG_DATA(CMSG_FIRSTHDR(&m)), sizeof y);
    printf("%d\n", y);
    printf("%d\n", CMSG_NXTHDR(&m, c) == d && CMSG_NXTHDR(&m, c)->cmsg_type == 9);
    printf("%d\n", CMSG_NXTHDR(&m, d) == NULL);
    printf("%d\n", CMSG_NXTHDR(&m, (struct cmsghdr *)NULL) == c);
    m.msg_controllen = one + hdr;
    printf("%d\n", CMSG_NXTHDR(&m, c) == d);
    m.msg_controllen = one + hdr - 1;
    printf("%d\n", CMSG_NXTHDR(&m, c) == NULL);
    m.msg_controllen = one;
    printf("%d\n", CMSG_NXTHDR(&m, c) == NULL);
    m.msg_controllen = one + CMSG_SPACE(1);
    c->cmsg_len = 0;
    printf("%d\n", CMSG_NXTHDR(&m, c) == NULL);
    c->cmsg_len = hdr - 1;
    printf("%d\n", CMSG_NXTHDR(&m, c) == NULL);
    c->cmsg_len = 200;
    printf("%d\n", CMSG_NXTHDR(&m, c) == NULL);
    m.msg_controllen = 0;
    printf("%d\n", CMSG_NXTHDR(&m, (struct cmsghdr *)NULL) == NULL);
    return 0;
}
