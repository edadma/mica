// `setvbuf` in each mode, before any output: unbuffered, line-buffered on a stdout that is not a
// terminal, fully buffered in the program's own 4 bytes, and fully buffered on a terminal;
// `setbuf` with a null buffer is unbuffered and with one fully buffered; any other mode, or a buffer
// of 0 bytes, is refused.
#include "test.h"
#include "files_prelude.h"
int main(void) { static char b[4]; pd(setvbuf(stdout, NULL, 3, 0) != 0); pd(setvbuf(stdout, b, _IOFBF, 0) != 0); fputs("E", stderr); return 0; }
