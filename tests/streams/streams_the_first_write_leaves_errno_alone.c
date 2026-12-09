// stdout's first write asks `_isatty` about fd 1, which sets ENOTTY when it is not a terminal; the
// write leaves `errno` as it found it.
#include "test.h"
#include "files_prelude.h"
int main(void) { errno = 0; putchar('x'); pd(errno); errno = 5; putchar('y'); pd(errno); return 0; }
