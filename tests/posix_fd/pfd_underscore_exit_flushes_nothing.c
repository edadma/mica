// _exit ends the program with its status at once: no atexit function runs and no stream is flushed,
// so what waits in stdout's buffer and in a file's is lost (POSIX.1-2024 _exit).
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
static void ran(void) { write(STDOUT_FILENO, "atexit ran", 10); }
int main(void) {
    FILE *f = fopen("f", "w");
    atexit(ran);
    fputs("lost", f);
    printf("lost");
    _exit(3);
    return 1;
}
