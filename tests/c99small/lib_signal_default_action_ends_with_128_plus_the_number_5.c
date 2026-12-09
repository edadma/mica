// A signal other than SIGABRT raised at SIG_DFL ends the program at once with 128 plus its number,
// calling no registered function and flushing nothing (`docs/libc.md` § Signals).
#include "test.h"
#define SIG SIGTERM
#include <signal.h>
static void h(void) { ps("handler"); }
int main(void) { atexit(h); ps("lost"); raise(SIG); ps("never"); return 0; }
