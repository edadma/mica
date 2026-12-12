// A number that is no signal — 0, 27, 29, 16, 40, -1, -6 — and SIG_ERR as a handler give SIG_ERR with
// errno EINVAL and change nothing; `raise` of a number that is no signal answers nonzero (C99
// §7.14.1.1p8, §7.14.2.1p3).
#include "test.h"
#include <signal.h>
#include <errno.h>
static volatile sig_atomic_t got;
static void h(int sig) { got = (sig_atomic_t)sig; }
static void show(void (*f)(int)) { ps(f == SIG_DFL ? "D " : f == SIG_IGN ? "I " : f == SIG_ERR ? "E " : f == h ? "h " : "? "); }

static void bad(int sig, void (*f)(int)) { errno = 0; show(signal(sig, f)); pd(errno); }
int main(void) {
    bad(0, h); bad(27, h); bad(29, h); bad(16, h); bad(40, h); bad(-1, h); bad(-6, h); bad(SIGINT, SIG_ERR); nl();
    show(signal(SIGINT, SIG_DFL)); show(signal(SIGINT, h)); bad(SIGINT, SIG_ERR); show(signal(SIGINT, SIG_DFL)); nl();
    pd(raise(0) != 0); pd(raise(30) != 0); pd(raise(40) != 0); pd(raise(16) != 0); pd(raise(-1) != 0); pd(raise(-15) != 0); nl();
    return 0;
}
