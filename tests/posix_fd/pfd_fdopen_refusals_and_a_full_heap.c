// fdopen of an fd that is not open — closed, never opened, negative, or with a 32-bit int one whose
// low 16 bits name stdout — is NULL with errno EBADF; with the heap full it still makes a stream,
// unbuffered, each byte reaching the fd as it is put; with every slot of the table taken it is NULL
// with errno EMFILE (POSIX.1-2024 fdopen).
#include "test.h"
#include "fd_prelude.h"
#include <errno.h>
#include <unistd.h>
static void e(FILE *f) { pd(f == NULL); pd(errno == EBADF); errno = 0; }
int main(void) {
    long wide = 65537L;
    int n = 0;
    FILE *f;
    errno = 0;
    pd(close(0));
    e(fdopen(0, "r")); e(fdopen(6, "w")); e(fdopen(-1, "r")); e(fdopen(sizeof(int) > 2 ? (int)wide : -2, "w")); eol();
    fflush(stdout);
    while (malloc(256)) ;
    while (malloc(1)) ;
    f = fdopen(STDOUT_FILENO, "w");
    printf("a"); fputs("u", f); fflush(stdout); nl(); fflush(stdout);
    while (fdopen(STDERR_FILENO, "w")) n++;
    pd(n == FOPEN_MAX - 4); pd(errno == EMFILE); eol();
    return 0;
}
