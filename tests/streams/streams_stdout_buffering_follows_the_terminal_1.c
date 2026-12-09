// Bytes put on stdout and stderr in turn: stdout is fully buffered when fd 1 is not a terminal, so
// everything on it comes out at `exit`, after stderr's; line-buffered when it is one, so each line
// comes out at its newline; stderr is unbuffered.
#include "test.h"
#include "files_prelude.h"
int main(void) {
    printf("a"); fputs("E", stderr); printf("b\n"); fputs("F", stderr); printf("c");
    return 0;
}
