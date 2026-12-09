// `getline` reads a line and its newline, the last one without a newline when the file ends there,
// answering the bytes stored with a NUL after them; at the end of the file before a byte it answers -1
// with the end-of-file indicator set and the buffer as it was. Its buffer starts at 16 bytes from malloc
// and grows by half again and 16 when a line and its NUL would not fit (POSIX.1-2024 getline).
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    char *line = NULL;
    size_t n = 0;
    ssize_t r;
    while ((r = getline(&line, &n, stdin)) != -1) {
        pd((int16_t)r); pu(n); pd(strlen(line) == (size_t)r); pd(line[r - 1] == '\n'); nl();
    }
    pd((int16_t)r); pd(feof(stdin) != 0); pd(ferror(stdin) != 0); ps(line); nl();
    return 0;
}
