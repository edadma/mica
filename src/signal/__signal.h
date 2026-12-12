/* What signal.h's members share (README.md § Porting): each signal's handling, indexed by its
   number and SIG_DFL with no mask and no flag until signal or sigaction sets another (raise's
   member); the mask of blocked signals, the set of pending ones, and the sending, taking and
   delivering of a signal (__yalibc_sig_send's member). */
#ifndef __YALIBC_SIGNAL_H
#define __YALIBC_SIGNAL_H

#include <signal.h>

/* One more than the largest signal number. */
#define __YALIBC_NSIG 40

/* Whether sig is a signal's number: 1 to 31 but the four numbers Linux gives signals POSIX has
   not (16, 27, 29, 30), and the realtime signals 32 to 39. */
#define __YALIBC_IS_SIGNAL(sig) \
    ((unsigned)(sig) < 32 ? (int)(0x97FEFFFEUL >> (sig) & 1) : (unsigned)(sig) < __YALIBC_NSIG)

#define __YALIBC_SIGBIT(sig) ((sigset_t)1 << (sig))

/* The signals nothing blocks, catches or ignores. */
#define __YALIBC_SIG_UNMASKABLE (__YALIBC_SIGBIT(SIGKILL) | __YALIBC_SIGBIT(SIGSTOP))
/* The signals whose default action does nothing: SIGCHLD, SIGURG and SIGWINCH, ignored; SIGCONT,
   which continues a process that already runs; and SIGTSTP, SIGTTIN and SIGTTOU, whose stop a
   process of an orphaned process group is not allowed (XSH 2.4.3) — the one process has no parent,
   so its group is orphaned and the signal is discarded. SIGSTOP alone stops the process. */
#define __YALIBC_SIG_DFL_IGNORED \
    (__YALIBC_SIGBIT(SIGCHLD) | __YALIBC_SIGBIT(SIGURG) | __YALIBC_SIGBIT(SIGWINCH) | __YALIBC_SIGBIT(SIGCONT) \
     | __YALIBC_SIGBIT(SIGTSTP) | __YALIBC_SIGBIT(SIGTTIN) | __YALIBC_SIGBIT(SIGTTOU))
/* The same set as 32 bits, every one of them being below 32. */
#define __YALIBC_SIG_DFL_IGNORED_LOW 0x10F60000UL
/* Every bit that is a signal's. */
#define __YALIBC_SIG_ALL 0xFF97FEFFFEULL

extern struct sigaction __yalibc_sigactions[__YALIBC_NSIG];

/* Null until a program uses POSIX's signals, then __yalibc_sig_send's member's way in for raise
   and signal, which do not name that member and so do not link it: with discard 0 it sends sig as
   raise does; otherwise it drops what is pending of sig where its handling now ignores it.
   raise's member defines the pointer and the table above; __yalibc_sig_send's defines the rest. */
extern void (*__yalibc_sig_hook)(int sig, int discard);

/* Sets __yalibc_sig_hook: called by each function after which raise must honour the mask or a
   handler's flags. */
void __yalibc_sig_full(void);

extern sigset_t __yalibc_sig_mask;
extern sigset_t __yalibc_sig_pending;

/* How many handlers have been called: a wait that ends when one has run reads it before and after. */
extern unsigned __yalibc_sig_caught;

/* sigqueue's queue, when a program has it: takes the oldest sending queued for sig, its si_code
   into *code and its value into *value, and answers 1, or 2 when another is still queued for sig;
   answers 0 when none is. Null in a program that links no member of sigqueue's. */
extern int (*__yalibc_sig_dequeue)(int sig, int *code, union sigval *value);

/* Sends sig, a signal's number, with si_code code and value as sigqueue sends (sigqueue's member):
   delivered at once where sig is not blocked, and queued with both where it is, to be delivered or
   taken with them later. Answers 0, or -1 with errno EAGAIN where the queue is full. */
int __yalibc_sig_queue(int sig, int code, union sigval value);

/* Generates the signal sig, a signal's number, sent with si_code code and value: left pending when
   sig is blocked, delivered at once otherwise. */
void __yalibc_sig_send(int sig, int code, union sigval value);

/* Takes the pending signal sig out of the pending set (or leaves it there while more of it are
   queued) and fills *info with what it was sent with. */
void __yalibc_sig_take(int sig, siginfo_t *info);

/* Delivers every pending signal that is not blocked, the lowest number first. */
void __yalibc_sig_flush(void);

/* The lowest signal of set, or 0 for the empty set. */
int __yalibc_sig_lowest(sigset_t set);

/* What sigsuspend, pause, sigwait, sigwaitinfo and sigtimedwait wait for (__yalibc_sig_wait's
   member): returns 1 once alarm's time or a timer's expiry has come, having told it (SIGALRM sent,
   or the timer's notification made), or 0 once CLOCK_MONOTONIC reads *until; with nothing to come
   and until null it never returns, nothing else being able to send a signal. */
int __yalibc_sig_wait(const struct timespec *until);

/* Null until a program makes a timer, then the timers' wait (__yalibc_timers' member), to which
   __yalibc_sig_wait hands its whole wait: it answers as __yalibc_sig_wait does, telling alarm's
   time and each timer's expiry in the order they come. __yalibc_sig_wait's member defines it. */
extern int (*__yalibc_sig_timer_wait)(const struct timespec *until);

/* Null until a program makes a timer, then the timers' part in __yalibc_sig_take (__yalibc_timers'
   member): with take 0 it answers whether a timer's signal sig is pending; otherwise it takes the
   first, its si_code SI_TIMER into *code and its sigev_value into *value, latches the timer's
   overrun count, and answers 1, or 2 when another timer's sig is still pending, or 0 where none
   is. __yalibc_sig_send's member defines it. */
extern int (*__yalibc_sig_timer_take)(int sig, int take, int *code, union sigval *value);

/* What sigwait, sigwaitinfo and sigtimedwait share (its own member): takes the lowest pending signal
   of *set into *info and answers its number; with none pending it waits, for ever where timeout is
   null, and answers -EAGAIN once timeout has passed, -EINVAL for a timeout that is no time, and
   -EINTR when a handler ran meanwhile. */
int __yalibc_sig_timedwait(const sigset_t *set, siginfo_t *info, const struct timespec *timeout);

/* The names sig2str and str2sig share, each signal's without its "SIG" at its number, below
   SIGRTMIN; "" at a number that is no signal (__yalibc_sig_names' member). */
extern const char __yalibc_sig_names[32][7];

/* Whether an alarm is set, and its time on CLOCK_MONOTONIC. */
extern int __yalibc_alarm_on;
extern struct timespec __yalibc_alarm_time;

#endif
