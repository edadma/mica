// The headers of ptypes_headers_together_1 in the other order, sys/types.h last: each type is still
// defined once and the repeated macros still agree. The same two lines.
#include <stdlib.h>
#include <sys/un.h>
#include <sys/socket.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>
#include <sys/types.h>
int main(void) {
    printf("%u %u %u %u %u\n", (unsigned)sizeof(off_t), (unsigned)sizeof(pid_t), (unsigned)sizeof(time_t),
           (unsigned)sizeof(mode_t), (unsigned)sizeof(sa_family_t));
    printf("%d %d %d %d %o\n", SEEK_SET, SEEK_CUR, SEEK_END, O_CLOEXEC, S_ISUID);
    return 0;
}
