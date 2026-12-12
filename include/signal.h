/* Signal handling (C99 §7.14 and POSIX.1-2024's signal.h, README.md § Porting). Derived from
   PDCLib's platform/example/include/signal.h (PDCLib, the Public Domain C Library, by Martin Baute
   and contributors, CC0 1.0, https://github.com/DevSolar/pdclib at commit
   38b588d2f97ca5346ebebfd01f05f318ef116692): the signal numbers are Linux's, as PDCLib's are, and
   SIG_DFL, SIG_ERR and SIG_IGN are pointers no function has. No signal arrives but by raise, kill
   and their kin, and by alarm and the timers where the library waits; each function is its own
   member. POSIX lets
   this header show time.h's names, and every name of sys/types.h ends in _t, which any POSIX header
   may define. */
#ifndef _SIGNAL_H
#define _SIGNAL_H

#include <sys/types.h>
#include <time.h>

/* The one width the CPU reads and writes in one access (stdint.h's SIG_ATOMIC_MIN and
   SIG_ATOMIC_MAX are its limits). */
typedef signed char sig_atomic_t;

/* A set of signals: bit n is signal n, 1 through SIGRTMAX; bit 0 is no signal's. */
#ifndef __YALIBC_SIGSET_T
#define __YALIBC_SIGSET_T
typedef unsigned long long sigset_t;
#endif

#define SIG_DFL ((void (*)(int))0)
#define SIG_ERR ((void (*)(int))-1)
#define SIG_IGN ((void (*)(int))1)

#define SIGHUP 1
#define SIGINT 2
#define SIGQUIT 3
#define SIGILL 4
#define SIGTRAP 5
#define SIGABRT 6
#define SIGBUS 7
#define SIGFPE 8
#define SIGKILL 9
#define SIGUSR1 10
#define SIGSEGV 11
#define SIGUSR2 12
#define SIGPIPE 13
#define SIGALRM 14
#define SIGTERM 15
#define SIGCHLD 17
#define SIGCONT 18
#define SIGSTOP 19
#define SIGTSTP 20
#define SIGTTIN 21
#define SIGTTOU 22
#define SIGURG 23
#define SIGXCPU 24
#define SIGXFSZ 25
#define SIGVTALRM 26
#define SIGWINCH 28
#define SIGSYS 31

/* The realtime signals, RTSIG_MAX (8) of them. */
#define SIGRTMIN 32
#define SIGRTMAX 39

/* The bytes sig2str's longest name takes, "RTMIN+3" and its null. */
#define SIG2STR_MAX 8

/* sigprocmask's and pthread_sigmask's how. */
#define SIG_BLOCK 0
#define SIG_UNBLOCK 1
#define SIG_SETMASK 2

/* sa_flags' bits, each within a 16-bit int. */
#define SA_NOCLDSTOP 1
#define SA_NOCLDWAIT 2
#define SA_SIGINFO 4
#define SA_ONSTACK 8
#define SA_RESTART 16
#define SA_NODEFER 32
#define SA_RESETHAND 64

/* ss_flags' bits and an alternate stack's sizes. */
#define SS_ONSTACK 1
#define SS_DISABLE 2
#define MINSIGSTKSZ 256
#define SIGSTKSZ 1024

/* sigev_notify's values. */
#define SIGEV_SIGNAL 0
#define SIGEV_NONE 1
#define SIGEV_THREAD 2

/* si_code's values: a signal's own reasons, positive, and the ways one is sent, 0 or less. */
#define ILL_ILLOPC 1
#define ILL_ILLOPN 2
#define ILL_ILLADR 3
#define ILL_ILLTRP 4
#define ILL_PRVOPC 5
#define ILL_PRVREG 6
#define ILL_COPROC 7
#define ILL_BADSTK 8
#define FPE_INTDIV 1
#define FPE_INTOVF 2
#define FPE_FLTDIV 3
#define FPE_FLTOVF 4
#define FPE_FLTUND 5
#define FPE_FLTRES 6
#define FPE_FLTINV 7
#define FPE_FLTSUB 8
#define SEGV_MAPERR 1
#define SEGV_ACCERR 2
#define BUS_ADRALN 1
#define BUS_ADRERR 2
#define BUS_OBJERR 3
#define TRAP_BRKPT 1
#define TRAP_TRACE 2
#define CLD_EXITED 1
#define CLD_KILLED 2
#define CLD_DUMPED 3
#define CLD_TRAPPED 4
#define CLD_STOPPED 5
#define CLD_CONTINUED 6
#define SI_USER 0
#define SI_QUEUE (-1)
#define SI_TIMER (-2)
#define SI_MESGQ (-3)
#define SI_ASYNCIO (-4)

/* The value sent with a signal. */
#ifndef __YALIBC_SIGVAL
#define __YALIBC_SIGVAL
union sigval {
    int sival_int;
    void *sival_ptr;
};
#endif

/* How an event is told. */
#ifndef __YALIBC_SIGEVENT
#define __YALIBC_SIGEVENT
struct sigevent {
    int sigev_notify;
    int sigev_signo;
    union sigval sigev_value;
    void (*sigev_notify_function)(union sigval);
    pthread_attr_t *sigev_notify_attributes;
};
#endif

/* What a handler set with SA_SIGINFO, sigwaitinfo and sigtimedwait are told of a signal. */
#ifndef __YALIBC_SIGINFO_T
#define __YALIBC_SIGINFO_T
typedef struct {
    int si_signo;
    int si_code;
    int si_errno;
    pid_t si_pid;
    uid_t si_uid;
    void *si_addr;
    int si_status;
    union sigval si_value;
} siginfo_t;
#endif

/* A signal's handling. sa_handler and sa_sigaction share their storage, as POSIX allows. */
struct sigaction {
    union {
        void (*__handler)(int);
        void (*__sigaction)(int, siginfo_t *, void *);
    } __sa;
    sigset_t sa_mask;
    int sa_flags;
};
#define sa_handler __sa.__handler
#define sa_sigaction __sa.__sigaction

/* An alternate stack. */
typedef struct {
    void *ss_sp;
    size_t ss_size;
    int ss_flags;
} stack_t;

/* The machine's state where a signal arrived: none is kept, a handler being called as a function. */
typedef struct {
    int __none;
} mcontext_t;

typedef struct __yalibc_ucontext {
    struct __yalibc_ucontext *uc_link;
    sigset_t uc_sigmask;
    stack_t uc_stack;
    mcontext_t uc_mcontext;
} ucontext_t;

void (*signal(int sig, void (*func)(int)))(int);
int raise(int sig);

int kill(pid_t pid, int sig);
int killpg(pid_t pgrp, int sig);
void psiginfo(const siginfo_t *pinfo, const char *message);
void psignal(int signum, const char *message);
int pthread_kill(pthread_t thread, int sig);
int pthread_sigmask(int how, const sigset_t *restrict set, sigset_t *restrict oset);
int sig2str(int signum, char *str);
int sigaction(int sig, const struct sigaction *restrict act, struct sigaction *restrict oact);
int sigaddset(sigset_t *set, int signo);
int sigaltstack(const stack_t *restrict ss, stack_t *restrict oss);
int sigdelset(sigset_t *set, int signo);
int sigemptyset(sigset_t *set);
int sigfillset(sigset_t *set);
int sigismember(const sigset_t *set, int signo);
int sigpending(sigset_t *set);
int sigprocmask(int how, const sigset_t *restrict set, sigset_t *restrict oset);
int sigqueue(pid_t pid, int signo, union sigval value);
int sigsuspend(const sigset_t *sigmask);
int sigtimedwait(const sigset_t *restrict set, siginfo_t *restrict info, const struct timespec *restrict timeout);
int sigwait(const sigset_t *restrict set, int *restrict sig);
int sigwaitinfo(const sigset_t *restrict set, siginfo_t *restrict info);
int str2sig(const char *restrict str, int *restrict pnum);

#endif
