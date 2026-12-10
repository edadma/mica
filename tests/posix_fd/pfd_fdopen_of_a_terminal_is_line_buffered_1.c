// A stream fdopen makes over an fd that is not a terminal is fully buffered: what is put waits until
// fclose, while write reaches the fd at once (POSIX.1-2024 fdopen; C99 §7.19.3p7).
#include <stdio.h>
#include <unistd.h>
int main(void) {
    FILE *f = fdopen(STDOUT_FILENO, "w");
    fputs("a\n", f); write(STDOUT_FILENO, "b\n", 2); fputs("c", f); write(STDOUT_FILENO, "d\n", 2);
    fclose(f);
    return 0;
}
