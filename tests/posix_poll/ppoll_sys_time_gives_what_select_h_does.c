// sys/time.h alone gives fd_set, FD_ZERO, FD_SET, FD_CLR, FD_ISSET, FD_SETSIZE and select, as
// sys/select.h does (POSIX.1-2024 sys/time.h), and sys/select.h after it defines nothing twice.
#include <sys/time.h>
static fd_set set;
static int (*sel)(int, fd_set *restrict, fd_set *restrict, fd_set *restrict, struct timeval *restrict) = select;
#include <sys/select.h>
#include <sys/time.h>
#include "test.h"
int main(void) {
    FD_ZERO(&set);
    FD_SET(3, &set);
    FD_SET(40, &set);
    pd(FD_ISSET(3, &set)); pd(FD_ISSET(4, &set)); pd(FD_ISSET(40, &set));
    FD_CLR(3, &set);
    pd(FD_ISSET(3, &set)); pd(FD_ISSET(40, &set));
    pd(FD_SETSIZE); pd(sel != 0);
    putchar('.'); nl();
    return 0;
}
