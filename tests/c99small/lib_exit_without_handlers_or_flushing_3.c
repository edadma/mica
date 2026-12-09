// `_Exit` ends the program with its status calling no registered function and flushing nothing: what
// waits in stdout's buffer is lost unless flushed first, and `_Exit` in a registered function stops
// the ones still to run (C99 §7.20.4.4).
#include "test.h"
static void one(void) { ps("1"); }
static void two(void) { ps("2"); fflush(stdout); _Exit(6); }
int main(void) { atexit(one); atexit(two); ps("main "); return 0; }
