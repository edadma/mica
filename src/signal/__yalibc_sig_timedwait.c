/* __yalibc_sig_timedwait: what sigwait, sigwaitinfo and sigtimedwait share (README.md § Porting).
   The lowest pending signal of *set is taken out of the pending set, *info filled with what it was
   sent with (a queued sending's si_code and value, or SI_USER), and its number answered. With none
   pending it waits: alarm's SIGALRM and the timers' signals are all that can arrive, so with
   neither to come and timeout null the wait has no end. It answers -EAGAIN once timeout has passed on CLOCK_MONOTONIC with none
   pending, -EINVAL for a timeout whose tv_nsec is outside [0, 1e9) or whose tv_sec is negative
   (looked at only when it has to wait), and -EINTR when a handler ran while it waited. SIGKILL and
   SIGSTOP in *set are passed over. */
#include <signal.h>
#include <errno.h>
#include <time.h>
#include "__signal.h"

int __yalibc_sig_timedwait(const sigset_t *set, siginfo_t *info, const struct timespec *timeout)
{
    sigset_t s = *set & __YALIBC_SIG_ALL & ~__YALIBC_SIG_UNMASKABLE;
    unsigned caught = __yalibc_sig_caught;
    struct timespec until;
    int sig, timed = 0;

    for (;;) {
        sig = __yalibc_sig_lowest(__yalibc_sig_pending & s);
        if (sig) {
            __yalibc_sig_take(sig, info);
            return sig;
        }
        if (__yalibc_sig_caught != caught)
            return -EINTR;
        if (timeout && !timed) {
            if (timeout->tv_sec < 0 || timeout->tv_nsec < 0 || timeout->tv_nsec >= 1000000000L)
                return -EINVAL;
            if (clock_gettime(CLOCK_MONOTONIC, &until) != 0) {
                until.tv_sec = 0;
                until.tv_nsec = 0;
            }
            until.tv_sec += timeout->tv_sec;
            until.tv_nsec += timeout->tv_nsec;
            if (until.tv_nsec >= 1000000000L) {
                until.tv_nsec -= 1000000000L;
                until.tv_sec++;
            }
            timed = 1;
        }
        if (!__yalibc_sig_wait(timed ? &until : 0))
            return -EAGAIN;
    }
}
