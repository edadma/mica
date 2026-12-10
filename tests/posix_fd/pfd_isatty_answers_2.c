// isatty answers 1, leaving errno alone, for each standard stream that is a terminal (POSIX.1-2024
// isatty).
#include "test.h"
#include "fd_prelude.h"
#include <errno.h>
#include <unistd.h>
int main(void) {
    errno = 0;
    pd(isatty(STDIN_FILENO)); pd(isatty(STDOUT_FILENO)); pd(isatty(STDERR_FILENO)); pd(errno); eol();
    return 0;
}
