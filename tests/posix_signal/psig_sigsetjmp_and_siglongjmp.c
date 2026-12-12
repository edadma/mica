// sigsetjmp answers 0, then what siglongjmp passes (1 for 0). With savemask not 0 siglongjmp puts
// back the mask of blocked signals as it was at sigsetjmp — out of a handler too, undoing the
// handler's mask — and delivers a pending signal that mask lets through before it jumps; with
// savemask 0 the mask is left as it is.
#include "test.h"
#include "fd_prelude.h"
#define nl() eol()
#include <setjmp.h>
#include <signal.h>
static sigjmp_buf env;
static void pmask(void) {
    sigset_t m;
    int i;
    sigprocmask(SIG_BLOCK, NULL, &m);
    ps("[");
    for (i = 1; i < 40; i++) if (sigismember(&m, i) == 1) pd(i);
    ps("]");
}
static void h(int sig) { (void)sig; ps("h"); pmask(); siglongjmp(env, 5); }
static void k(int sig) { (void)sig; ps("k "); }
int main(void) {
    struct sigaction a;
    sigset_t m;
    int r;

    sigemptyset(&m); sigaddset(&m, SIGINT); sigprocmask(SIG_SETMASK, &m, NULL);
    r = sigsetjmp(env, 1);
    pd(r); pmask();
    if (r == 0) { sigaddset(&m, SIGTERM); sigprocmask(SIG_SETMASK, &m, NULL); pmask(); siglongjmp(env, 3); }
    nl();

    r = sigsetjmp(env, 0);
    pd(r); pmask();
    if (r == 0) { sigaddset(&m, SIGQUIT); sigprocmask(SIG_SETMASK, &m, NULL); siglongjmp(env, 0); }
    nl();

    sigemptyset(&m); sigprocmask(SIG_SETMASK, &m, NULL);
    memset(&a, 0, sizeof a); a.sa_handler = h; sigemptyset(&a.sa_mask); sigaction(SIGUSR1, &a, NULL);
    r = sigsetjmp(env, 1);
    if (r == 0) raise(SIGUSR1);
    pd(r); pmask(); nl();

    a.sa_handler = k; sigaction(SIGUSR2, &a, NULL);
    r = sigsetjmp(env, 1);
    if (r == 0) {
        sigaddset(&m, SIGUSR2); sigprocmask(SIG_SETMASK, &m, NULL);
        raise(SIGUSR2); ps("p "); siglongjmp(env, 2);
    }
    pd(r); pmask(); nl();
    pd(sizeof(sigjmp_buf) >= sizeof(jmp_buf) + sizeof(sigset_t)); nl();
    return 0;
}
