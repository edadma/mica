// Each of the descriptor functions is a member of the library of its own, and the stream functions
// reach the system through the stubs, not through them: a program defining its own read, write,
// close, open or fileno keeps it, and printf and fopen still work beneath it.
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
ssize_t read(int fd, void *buf, size_t n) { (void)buf; return fd + (ssize_t)n; }
ssize_t write(int fd, const void *buf, size_t n) { (void)buf; return fd * 2 + (ssize_t)n; }
int close(int fd) { return fd + 100; }
int open(const char *path, int oflag, ...) { (void)path; return oflag + 200; }
int fileno(FILE *f) { return f == stdout ? 300 : 301; }
int main(void) {
    char b[1];
    printf("%d %d %d %d %d ", (int)read(1, b, 2), (int)write(3, b, 4), close(5), open("x", 6), fileno(stdout));
    printf("%d\n", fopen("x", "r") == NULL);
    return 0;
}
