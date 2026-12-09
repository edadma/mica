// SIGABRT at SIG_DFL ends the program as `abort` does, through `_abort` (status 134), calling and
// flushing nothing; `abort` raises SIGABRT, so a handler runs first, and when it returns, or the
// signal is ignored, the program is aborted all the same; a handler that does not return — `longjmp`
// or `exit`, which calls the registered functions and flushes — keeps it going (C99 §7.20.4.1).
#include "test.h"
#include <signal.h>
#include <setjmp.h>
static jmp_buf env;
static void back(int sig) { longjmp(env, sig); }
int main(void) {
    int r;
    signal(SIGABRT, back);
    if ((r = setjmp(env)) == 0) abort();
    printf("back %d\n", r);
    return 0;
}
