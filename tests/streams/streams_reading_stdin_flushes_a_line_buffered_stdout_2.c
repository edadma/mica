// Before stdin is refilled a line-buffered stdout is flushed, so a prompt shows before the program
// waits; a fully buffered stdout is not.
#include "test.h"
#include "files_prelude.h"
int main(void) {
    printf("prompt"); pd(getchar()); fputs("E", stderr);
    return 0;
}
