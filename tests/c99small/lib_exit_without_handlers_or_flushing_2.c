// `_Exit` ends the program with its status calling no registered function and flushing nothing: what
// waits in stdout's buffer is lost unless flushed first, and `_Exit` in a registered function stops
// the ones still to run (C99 §7.20.4.4).
#include "test.h"
int main(void) { ps("kept"); fflush(stdout); _Exit(4); return 0; }
