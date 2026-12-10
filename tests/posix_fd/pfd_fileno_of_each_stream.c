// fileno answers stdin's, stdout's and stderr's fds, 0, 1 and 2, and fopen's stream's the fd it
// opened, the lowest free; a memory stream has none: -1 with errno EBADF (POSIX.1-2024 fileno).
#include "test.h"
#include "fd_prelude.h"
#include <errno.h>
#include <unistd.h>
int main(void) {
    char m[4];
    FILE *f = fopen("f", "r"), *g = fmemopen(m, sizeof m, "w");
    pd(fileno(stdin)); pd(fileno(stdout)); pd(fileno(stderr)); pd(fileno(f));
    errno = 0; pd(fileno(g)); pd(errno == EBADF);
    pd(STDIN_FILENO); pd(STDOUT_FILENO); pd(STDERR_FILENO); eol();
    fclose(f); fclose(g);
    return 0;
}
