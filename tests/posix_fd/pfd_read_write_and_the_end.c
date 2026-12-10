// write puts bytes in a file and read takes them back: fewer than asked at the end, then 0 there as
// often as asked; a count of 0 reads or writes nothing and answers 0 (POSIX.1-2024 read, write).
#include "test.h"
#include "fd_prelude.h"
#include <fcntl.h>
#include <unistd.h>
int main(void) {
    char b[8];
    int fd = open("f", O_WRONLY | O_CREAT, 0644);
    pd(fd); pd(write(fd, "hello", 5)); pd(write(fd, "", 0)); pd(close(fd)); eol();
    fd = open("f", O_RDONLY);
    pd(fd); pd(read(fd, b, 3)); bytes(b, 3); eol();
    pd(read(fd, b, 8)); bytes(b, 2); eol();
    pd(read(fd, b, 8)); pd(read(fd, b, 8)); pd(read(fd, b, 0)); eol();
    pd(lseek(fd, 0, SEEK_SET)); pd(read(fd, b, 0)); pd(read(fd, b, 5)); bytes(b, 5); eol();
    pd(close(fd)); eol();
    return 0;
}
