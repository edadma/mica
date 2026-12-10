// fdopen makes a stream over an fd from open that reads from the fd's offset, fileno answering the
// fd and errno left alone; fclose closes the fd, so a read of it is then EBADF; w truncates nothing;
// a over an fd opened with O_APPEND counts its waiting output at the end; r+ reads and writes
// (POSIX.1-2024 fdopen).
#include "test.h"
#include "fd_prelude.h"
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
int main(void) {
    char b[16];
    int fd = open("f", O_RDONLY);
    FILE *f;
    pd(lseek(fd, 6, SEEK_SET));
    errno = 0; f = fdopen(fd, "r"); pd(f != NULL); pd(errno); pd(fileno(f) == fd);
    ps(fgets(b, sizeof b, f));
    pd(fgetc(f) == EOF); pd(fclose(f)); errno = 0; pd(read(fd, b, 1)); pd(errno == EBADF); eol();
    fd = open("f", O_WRONLY); f = fdopen(fd, "w"); fputs("HE", f); pd(fclose(f));
    fd = open("g", O_WRONLY | O_APPEND); f = fdopen(fd, "a");
    pd(ftell(f)); fputs("3", f); pd(ftell(f)); pd(fclose(f));
    fd = open("g", O_RDWR); f = fdopen(fd, "r+");
    pd(fgetc(f)); fseek(f, 0L, SEEK_CUR); fputc('x', f); pd(ftell(f)); pd(fclose(f)); eol();
    return 0;
}
