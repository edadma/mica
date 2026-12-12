/* __yalibc_sig_send: POSIX's sending and delivering of signals, and the state it keeps (__signal.h,
   README.md § Porting) — the mask of blocked signals, the pending set, the count of handlers
   called. A program reaches it by calling a function that needs it (sigaction, sigprocmask, kill,
   the waits, ...); from then on raise sends through it too, by way of __yalibc_sig_hook, which
   __yalibc_sig_full and every delivery here set. A program of raise and signal alone never links
   this member.

   A blocked signal is left pending. One delivered takes its action:

   - ignored (SIG_IGN, or SIG_DFL for a signal whose default action does nothing): nothing happens;
   - SIG_DFL otherwise ends the program as raise's member says; SIGSTOP stops the process, and
     nothing can continue the one process there is: it waits for ever;
   - a handler is called with the mask it asked for added to the blocked signals — sa_mask, and the
     signal itself unless SA_NODEFER — and the mask is put back when it returns, whereupon every
     pending signal no longer blocked is delivered, the lowest number first. With SA_RESETHAND the
     handling goes back to SIG_DFL first (of every signal, SIGILL and SIGTRAP too) and SA_SIGINFO is
     cleared; with SA_SIGINFO the handler is given the siginfo_t and a ucontext_t holding the mask it
     interrupted. */
#include <signal.h>
#include "__port.h"
#include "__signal.h"

sigset_t __yalibc_sig_mask;
sigset_t __yalibc_sig_pending;
unsigned __yalibc_sig_caught;
int (*__yalibc_sig_dequeue)(int sig, int *code, union sigval *value);
int (*__yalibc_sig_timer_take)(int sig, int take, int *code, union sigval *value);

static const union sigval no_value;

/* raise's and signal's way in: sends sig as raise does, or, with discard not 0, drops what is
   pending of sig where its handling now ignores it (XSH 2.4.3). */
static void hook(int sig, int discard)
{
    siginfo_t info;

    if (!discard)
        __yalibc_sig_send(sig, SI_USER, no_value);
    else {
        void (*h)(int) = __yalibc_sigactions[sig].sa_handler;

        if (h == SIG_IGN || (h == SIG_DFL && (__YALIBC_SIGBIT(sig) & __YALIBC_SIG_DFL_IGNORED)))
            while (__yalibc_sig_pending & __YALIBC_SIGBIT(sig))
                __yalibc_sig_take(sig, &info);
    }
}

void __yalibc_sig_full(void)
{
    __yalibc_sig_hook = hook;
}

/* *info for the signal sig sent by the one process, id 1 and user 0, with code and value. */
static void fill(siginfo_t *info, int sig, int code, union sigval value)
{
    info->si_signo = sig;
    info->si_code = code;
    info->si_errno = 0;
    info->si_pid = 1;
    info->si_uid = 0;
    info->si_addr = 0;
    info->si_status = 0;
    info->si_value = value;
}

/* Takes sig's action. */
static void deliver(int sig, siginfo_t *info)
{
    struct sigaction *a = &__yalibc_sigactions[sig];
    void (*h)(int) = a->sa_handler;
    sigset_t bit = __YALIBC_SIGBIT(sig), old;
    int flags;

    if (h == SIG_IGN)
        return;
    if (h == SIG_DFL) {
        if (bit & __YALIBC_SIG_DFL_IGNORED)
            return;
        if (sig == SIGSTOP)
            for (;;)
                ;
        if (sig == SIGABRT)
            _abort();
        _exit(128 + sig);
    }
    __yalibc_sig_hook = hook;
    flags = a->sa_flags;
    old = __yalibc_sig_mask;
    if (!(flags & SA_NODEFER))
        __yalibc_sig_mask |= bit;
    __yalibc_sig_mask = (__yalibc_sig_mask | a->sa_mask) & ~__YALIBC_SIG_UNMASKABLE;
    if (flags & SA_RESETHAND) {
        a->sa_handler = SIG_DFL;
        a->sa_flags = flags & ~SA_SIGINFO;
    }
    __yalibc_sig_caught++;
    if (flags & SA_SIGINFO) {
        ucontext_t uc;

        uc.uc_link = 0;
        uc.uc_sigmask = old;
        uc.uc_stack.ss_sp = 0;
        uc.uc_stack.ss_size = 0;
        uc.uc_stack.ss_flags = SS_DISABLE;
        uc.uc_mcontext.__none = 0;
        ((void (*)(int, siginfo_t *, void *))h)(sig, info, &uc);
    } else
        h(sig);
    __yalibc_sig_mask = old;
    __yalibc_sig_flush();
}

int __yalibc_sig_lowest(sigset_t set)
{
    int sig;

    if (set == 0)
        return 0;
    for (sig = 0; !(set & 1); sig++)
        set >>= 1;
    return sig;
}

void __yalibc_sig_take(int sig, siginfo_t *info)
{
    union sigval value = no_value;
    int queued = 0, code = SI_USER;

    if (__yalibc_sig_dequeue)
        queued = __yalibc_sig_dequeue(sig, &code, &value);
    if (__yalibc_sig_timer_take) {
        if (!queued)
            queued = __yalibc_sig_timer_take(sig, 1, &code, &value);
        else if (queued == 1 && __yalibc_sig_timer_take(sig, 0, 0, 0))
            queued = 2;
    }
    if (queued < 2)
        __yalibc_sig_pending &= ~__YALIBC_SIGBIT(sig);
    fill(info, sig, code, value);
}

void __yalibc_sig_flush(void)
{
    int sig;
    siginfo_t info;

    while ((sig = __yalibc_sig_lowest(__yalibc_sig_pending & ~__yalibc_sig_mask)) != 0) {
        __yalibc_sig_take(sig, &info);
        deliver(sig, &info);
    }
}

void __yalibc_sig_send(int sig, int code, union sigval value)
{
    siginfo_t info;

    if (__yalibc_sig_mask & __YALIBC_SIGBIT(sig)) {
        __yalibc_sig_pending |= __YALIBC_SIGBIT(sig);
        return;
    }
    fill(&info, sig, code, value);
    deliver(sig, &info);
}
