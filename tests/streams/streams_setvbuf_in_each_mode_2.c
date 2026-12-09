// `setvbuf` in each mode, before any output: unbuffered, line-buffered on a stdout that is not a
// terminal, fully buffered in the program's own 4 bytes, and fully buffered on a terminal;
// `setbuf` with a null buffer is unbuffered and with one fully buffered; any other mode, or a buffer
// of 0 bytes, is refused.
#include "test.h"
#include "files_prelude.h"
int main(void) { setvbuf(stdout, NULL, _IOLBF, 0); printf("a"); fputs("E", stderr); printf("b\nc"); fputs("F", stderr); return 0; }
