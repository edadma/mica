// SIGABRT at SIG_DFL ends the program as `abort` does, through `_abort` (status 134), calling and
// flushing nothing; `abort` raises SIGABRT, so a handler runs first, and when it returns, or the
// signal is ignored, the program is aborted all the same; a handler that does not return — `longjmp`
// or `exit`, which calls the registered functions and flushes — keeps it going (C99 §7.20.4.1).
#include "test.h"
#include <signal.h>
static void caught(int sig) { fprintf(stderr, "caught %d %d\n", sig, signal(SIGABRT, SIG_IGN) == SIG_DFL); }
int main(void) { signal(SIGABRT, caught); ps("lost"); abort(); ps("never"); return 0; }
