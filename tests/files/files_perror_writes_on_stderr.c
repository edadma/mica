// `perror` writes its string, a colon and a space — not for a null or empty string — then
// `strerror(errno)` and a newline, on stderr, in the host C library's words.
#include "test.h"
#include "files_prelude.h"
int main(void) {
    printf("out\n");
    errno = ENOENT; perror("open");
    errno = EACCES; perror("");
    errno = EBADF; perror(NULL);
    errno = EMFILE; perror("x");
    return 0;
}
