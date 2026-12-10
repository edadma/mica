// write reaches the fd at once, past stdout's buffer: what printf put in the buffer before it comes
// out after it, unless fflush wrote it first (POSIX.1-2024 write; XSH 2.5.1, the interaction of a
// stream and its fd).
#include <stdio.h>
#include <unistd.h>
int main(void) {
    printf("a"); write(STDOUT_FILENO, "b", 1); fflush(stdout); write(STDOUT_FILENO, "c", 1);
    printf("d\n"); fflush(stdout); write(STDOUT_FILENO, "e\n", 2);
    printf("f\n"); write(STDOUT_FILENO, "g\n", 2);
    return 0;
}
