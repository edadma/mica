/* posix_ipc/'s helpers for aio.h, after test.h and fd_prelude.h, with aio.h, errno.h and unistd.h
   included. E prints an answer and errno, 7 before the call; st an operation's error and return
   statuses; text n bytes and a space; got is an SA_SIGINFO handler printing s, the signal, si_code
   and the value; catch sets it for a signal. */
#define E(x) (errno = 7, pd((int16_t)(x)), pd(errno))
static void st(struct aiocb *cb) { pd(aio_error(cb)); pd((int16_t)aio_return(cb)); }
static void text(const char *p, int n) { int i; for (i = 0; i < n; i++) putchar(p[i]); putchar(' '); }
static void got(int sig, siginfo_t *si, void *ctx) { (void)ctx; ps("s"); pd(sig); pd(si->si_code); pd(si->si_value.sival_int); }
static void catch(int sig) {
    struct sigaction a;

    memset(&a, 0, sizeof a); a.sa_sigaction = got; sigemptyset(&a.sa_mask); a.sa_flags = SA_SIGINFO;
    sigaction(sig, &a, NULL);
}
