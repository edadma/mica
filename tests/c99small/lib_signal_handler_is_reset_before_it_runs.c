// The reset happens before the handler runs, so the handler sees SIG_DFL: one that installs itself
// again is called on every raise, one that installs SIG_IGN only on the first (C99 §7.14.1.1p3).
#include "test.h"
#include <signal.h>
#include <errno.h>
static volatile sig_atomic_t got;
static void h(int sig) { got = (sig_atomic_t)sig; }
static void show(void (*f)(int)) { ps(f == SIG_DFL ? "D " : f == SIG_IGN ? "I " : f == SIG_ERR ? "E " : f == h ? "h " : "? "); }

static int calls;
static void again(int sig) { calls++; show(signal(sig, again)); }
static void once(int sig) { calls++; show(signal(sig, SIG_IGN)); }
int main(void) {
    signal(SIGINT, again); raise(SIGINT); raise(SIGINT); pd(calls);
    signal(SIGTERM, once); raise(SIGTERM); raise(SIGTERM); pd(calls);
    show(signal(SIGTERM, SIG_DFL));
    nl();
    return 0;
}
