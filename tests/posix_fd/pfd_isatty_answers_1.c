// isatty answers 0 with errno ENOTTY for an open fd that is not a terminal: a file, and the standard
// streams where none is one (POSIX.1-2024 isatty).
#include "test.h"
#include "fd_prelude.h"
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
int main(void) {
    int fd = open("f", O_RDONLY), i;
    errno = 0; pd(isatty(fd)); pd(errno == ENOTTY);
    for (i = 0; i < 3; i++) { errno = 0; pd(isatty(i)); pd(errno == ENOTTY); }
    pd(close(fd)); eol();
    return 0;
}
