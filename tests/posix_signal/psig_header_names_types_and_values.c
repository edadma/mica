// signal.h defines every signal POSIX.1-2024 names, with Linux's numbers, eight realtime signals,
// the how values, the SA_ flags as seven different bits, the stack and sigevent constants, every
// si_code, and the types with their members.
#include "test.h"
#include "fd_prelude.h"
#define nl() eol()
#include <signal.h>
#if !defined ILL_ILLOPC || !defined ILL_ILLOPN || !defined ILL_ILLADR || !defined ILL_ILLTRP || !defined ILL_PRVOPC \
    || !defined ILL_PRVREG || !defined ILL_COPROC || !defined ILL_BADSTK || !defined FPE_INTDIV || !defined FPE_INTOVF \
    || !defined FPE_FLTDIV || !defined FPE_FLTOVF || !defined FPE_FLTUND || !defined FPE_FLTRES || !defined FPE_FLTINV \
    || !defined FPE_FLTSUB || !defined SEGV_MAPERR || !defined SEGV_ACCERR || !defined BUS_ADRALN || !defined BUS_ADRERR \
    || !defined BUS_OBJERR || !defined TRAP_BRKPT || !defined TRAP_TRACE || !defined CLD_EXITED || !defined CLD_KILLED \
    || !defined CLD_DUMPED || !defined CLD_TRAPPED || !defined CLD_STOPPED || !defined CLD_CONTINUED
#error a si_code is missing
#endif
#if !defined sa_handler && 0
#error
#endif
int main(void) {
    struct sigevent ev;
    struct sigaction a;
    siginfo_t si;
    stack_t st;
    ucontext_t uc;
    mcontext_t mc;
    struct timespec ts;
    pthread_t t = 1;
    pthread_attr_t at;
    uid_t u = 0;
    pid_t p = -1;
    size_t z = sizeof(sigset_t);
    sig_atomic_t f = 1;

    pd(SIGHUP); pd(SIGINT); pd(SIGQUIT); pd(SIGILL); pd(SIGTRAP); pd(SIGABRT); pd(SIGBUS); pd(SIGFPE); pd(SIGKILL);
    pd(SIGUSR1); pd(SIGSEGV); pd(SIGUSR2); pd(SIGPIPE); pd(SIGALRM); pd(SIGTERM); nl();
    pd(SIGCHLD); pd(SIGCONT); pd(SIGSTOP); pd(SIGTSTP); pd(SIGTTIN); pd(SIGTTOU); pd(SIGURG); pd(SIGXCPU); pd(SIGXFSZ);
    pd(SIGVTALRM); pd(SIGWINCH); pd(SIGSYS); pd(SIGRTMIN); pd(SIGRTMAX); nl();
    pd(SIG_BLOCK != SIG_UNBLOCK && SIG_BLOCK != SIG_SETMASK && SIG_UNBLOCK != SIG_SETMASK);
    pd((SA_NOCLDSTOP | SA_ONSTACK | SA_RESETHAND | SA_RESTART | SA_SIGINFO | SA_NOCLDWAIT | SA_NODEFER) == 127);
    pd(SA_NOCLDSTOP + SA_ONSTACK + SA_RESETHAND + SA_RESTART + SA_SIGINFO + SA_NOCLDWAIT + SA_NODEFER == 127);
    pd(SS_ONSTACK != SS_DISABLE && MINSIGSTKSZ <= SIGSTKSZ);
    pd(SIGEV_NONE != SIGEV_SIGNAL && SIGEV_NONE != SIGEV_THREAD && SIGEV_SIGNAL != SIGEV_THREAD);
    pd(SIG2STR_MAX); pd(SIGRTMAX - SIGRTMIN + 1); nl();
    pd(SI_USER); pd(SI_QUEUE); pd(SI_TIMER); pd(SI_ASYNCIO); pd(SI_MESGQ); nl();

    ev.sigev_notify = SIGEV_NONE; ev.sigev_signo = 0; ev.sigev_value.sival_ptr = &ev; ev.sigev_value.sival_int = 0;
    ev.sigev_notify_function = 0; ev.sigev_notify_attributes = &at;
    a.sa_handler = SIG_DFL; a.sa_sigaction = 0; a.sa_mask = 0; a.sa_flags = 0;
    si.si_signo = 0; si.si_code = 0; si.si_errno = 0; si.si_pid = p; si.si_uid = u; si.si_addr = 0; si.si_status = 0;
    si.si_value = ev.sigev_value;
    st.ss_sp = 0; st.ss_size = z; st.ss_flags = SS_DISABLE;
    mc = uc.uc_mcontext; (void)mc;
    uc.uc_link = &uc; uc.uc_sigmask = a.sa_mask; uc.uc_stack = st;
    ts.tv_sec = 0; ts.tv_nsec = 0;
    pd(z); pd(sizeof(pid_t) == sizeof(int)); pd((pid_t)-1 < 0); pd(t + f + (int)ts.tv_sec + si.si_pid + (int)uc.uc_stack.ss_size); nl();
    return 0;
}
