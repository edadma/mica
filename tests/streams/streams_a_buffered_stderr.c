// stderr given a buffer holds its bytes until it is flushed.
#include "test.h"
#include "files_prelude.h"
int main(void) {
    static char b[BUFSIZ];
    setbuf(stderr, b); setvbuf(stdout, NULL, _IONBF, 0);
    fprintf(stderr, "E%d", 1); printf("a"); fflush(stderr); printf("b"); fputs("F", stderr);
    return 0;
}
