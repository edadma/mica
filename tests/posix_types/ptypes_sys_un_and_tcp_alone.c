// sys/un.h compiles alone (with netinet/tcp.h, which needs nothing, after it): struct sockaddr_un is
// its family and then 108 bytes of path, sun_family the sa_family_t sys/socket.h has, and TCP_NODELAY
// is Linux's 1. Prints the bytes of sa_family_t, of sun_path and of the structure, the path's offset,
// a path written and read back, and TCP_NODELAY.
#include <sys/un.h>
#include <netinet/tcp.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
int main(void) {
    struct sockaddr_un a;
    a.sun_family = 1; strcpy(a.sun_path, "/tmp/s");
    printf("%u %u %u %u %d %s %d\n", (unsigned)sizeof(sa_family_t), (unsigned)sizeof a.sun_path,
           (unsigned)sizeof a, (unsigned)offsetof(struct sockaddr_un, sun_path), a.sun_family, a.sun_path, TCP_NODELAY);
    return 0;
}
