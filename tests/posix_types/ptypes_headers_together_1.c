// sys/types.h first, then every header that defines one of its types too — time.h, sys/stat.h,
// fcntl.h, unistd.h, stdio.h, sys/socket.h, sys/un.h, stdlib.h — compile together: each type is
// defined once, under the guard they share, and the macros they repeat (SEEK_, O_CLOEXEC, O_CLOFORK,
// the permission bits) agree. Prints the bytes of off_t, pid_t, time_t, mode_t and sa_family_t, then
// SEEK_SET..SEEK_END, O_CLOEXEC and S_ISUID.
#include <sys/types.h>
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <stdlib.h>
int main(void) {
    printf("%u %u %u %u %u\n", (unsigned)sizeof(off_t), (unsigned)sizeof(pid_t), (unsigned)sizeof(time_t),
           (unsigned)sizeof(mode_t), (unsigned)sizeof(sa_family_t));
    printf("%d %d %d %d %o\n", SEEK_SET, SEEK_CUR, SEEK_END, O_CLOEXEC, S_ISUID);
    return 0;
}
