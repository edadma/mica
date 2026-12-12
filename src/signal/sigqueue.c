/* sigqueue: sends the signal signo with value to the process pid, or with signo 0 only checks that
   it could (POSIX.1-2024). pid must be the one process, getpid()'s; any other answers -1 with errno
   ESRCH, and a number that is neither 0 nor a signal -1 with EINVAL. A signal not blocked is
   delivered at once, a handler set with SA_SIGINFO seeing si_code SI_QUEUE and value. A blocked one
   is queued, each sending with its own value, and they are delivered or taken by sigwaitinfo the
   oldest first for a signal; SIGQUEUE_MAX (32) sendings may be queued at once, over all signals,
   and one more answers -1 with EAGAIN. __yalibc_sig_queue is the same sending with the si_code
   given, kept with the value while the signal waits. */
#include <signal.h>
#include <errno.h>
#include <limits.h>
#include <unistd.h>
#include "__signal.h"

static struct {
    unsigned char sig;
    signed char code;
    union sigval value;
} queue[SIGQUEUE_MAX];
static int queued;

static int dequeue(int sig, int *code, union sigval *value)
{
    int i, found = 0;

    for (i = 0; i < queued; i++)
        if (queue[i].sig == sig) {
            if (found)
                return 2;
            found = 1;
            *code = queue[i].code;
            *value = queue[i].value;
            queued--;
            for (; i < queued; i++)
                queue[i] = queue[i + 1];
            i = -1;
        }
    return found;
}

int __yalibc_sig_queue(int sig, int code, union sigval value)
{
    if (__yalibc_sig_mask & __YALIBC_SIGBIT(sig)) {
        if (queued == SIGQUEUE_MAX) {
            errno = EAGAIN;
            return -1;
        }
        queue[queued].sig = (unsigned char)sig;
        queue[queued].code = (signed char)code;
        queue[queued].value = value;
        queued++;
        __yalibc_sig_dequeue = dequeue;
        __yalibc_sig_pending |= __YALIBC_SIGBIT(sig);
    } else
        __yalibc_sig_send(sig, code, value);
    return 0;
}

int sigqueue(pid_t pid, int signo, union sigval value)
{
    if (signo != 0 && !__YALIBC_IS_SIGNAL(signo)) {
        errno = EINVAL;
        return -1;
    }
    if (pid != getpid()) {
        errno = ESRCH;
        return -1;
    }
    if (signo == 0)
        return 0;
    return __yalibc_sig_queue(signo, SI_QUEUE, value);
}
