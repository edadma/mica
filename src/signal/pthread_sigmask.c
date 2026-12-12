/* pthread_sigmask: reads the mask of blocked signals into *oset, where oset is not null, then, where
   set is not null, adds *set to it (SIG_BLOCK), takes *set out of it (SIG_UNBLOCK) or makes it *set
   (SIG_SETMASK) (POSIX.1-2024). The one thread's mask is the process's. SIGKILL and SIGSTOP are
   never blocked, and asking is no error. Every pending signal the new mask lets through is
   delivered before it returns, the lowest number first. It answers 0, or EINVAL, the mask
   untouched, for any other how where set is not null. */
#include <signal.h>
#include <errno.h>
#include "__signal.h"

int pthread_sigmask(int how, const sigset_t *restrict set, sigset_t *restrict oset)
{
    sigset_t old = __yalibc_sig_mask;

    if (set) {
        sigset_t s = *set & __YALIBC_SIG_ALL & ~__YALIBC_SIG_UNMASKABLE;

        if (how == SIG_BLOCK)
            s |= old;
        else if (how == SIG_UNBLOCK)
            s = old & ~s;
        else if (how != SIG_SETMASK)
            return EINVAL;
        if (oset)
            *oset = old;
        __yalibc_sig_mask = s;
        __yalibc_sig_full();
        __yalibc_sig_flush();
    } else if (oset)
        *oset = old;
    return 0;
}
