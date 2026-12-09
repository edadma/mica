// `signal` answers the handling it replaces, SIG_DFL at first; a signal ignored is raised to no effect;
// a handler is called with its number and reset to SIG_DFL before it runs; each signal keeps its own
// handling (C99 §7.14.1.1, §7.14.2.1).
#include "test.h"
#include <signal.h>
#include <errno.h>
static volatile sig_atomic_t got;
static void h(int sig) { got = (sig_atomic_t)sig; }
static void show(void (*f)(int)) { ps(f == SIG_DFL ? "D " : f == SIG_IGN ? "I " : f == SIG_ERR ? "E " : f == h ? "h " : "? "); }

int main(void) {
    show(signal(SIGINT, h)); show(signal(SIGINT, SIG_IGN));
    pd(raise(SIGINT)); pd(got);
    show(signal(SIGINT, h));
    pd(raise(SIGINT)); pd(got);
    show(signal(SIGINT, h));
    got = 0;
    pd(raise(SIGINT)); pd(got);
    show(signal(SIGTERM, h)); pd(raise(SIGTERM)); pd(got);
    show(signal(SIGABRT, SIG_DFL));
    nl();
    show(signal(SIGFPE, SIG_IGN)); show(signal(SIGILL, SIG_IGN)); show(signal(SIGSEGV, h));
    show(signal(SIGFPE, SIG_DFL)); show(signal(SIGILL, SIG_DFL)); show(signal(SIGSEGV, SIG_DFL));
    nl();
    return 0;
}
