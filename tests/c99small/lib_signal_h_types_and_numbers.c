// `sig_atomic_t` is `signed char`, with `stdint.h`'s limits; the signal numbers are Linux's; SIG_DFL,
// SIG_IGN and SIG_ERR are three different pointers (C99 §7.14p2-p4, §7.18.3).
#include "test.h"
#include <signal.h>
int main(void) {
    sig_atomic_t v = (sig_atomic_t)200;
    pd(sizeof(sig_atomic_t)); pd(SIG_ATOMIC_MIN); pd(SIG_ATOMIC_MAX); pd(v); pd((sig_atomic_t)-1 < 0); nl();
    pd(SIGINT); pd(SIGILL); pd(SIGABRT); pd(SIGFPE); pd(SIGSEGV); pd(SIGTERM);
    pd(SIG_DFL != SIG_IGN && SIG_IGN != SIG_ERR && SIG_DFL != SIG_ERR); nl();
    return 0;
}
