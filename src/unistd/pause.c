/* pause: waits until a signal's handler has run, then answers -1 with errno EINTR (POSIX.1-2024).
   Only alarm's SIGALRM can arrive while it waits (docs/libc.md § Signals): with a handler it ends
   the wait, at SIG_DFL it ends the program, and ignored, blocked or never set it leaves pause
   waiting for ever. */
#include <unistd.h>
#include <errno.h>
#include "__signal.h"

int pause(void)
{
    unsigned caught = __yalibc_sig_caught;

    while (__yalibc_sig_caught == caught)
        __yalibc_sig_wait(0);
    errno = EINTR;
    return -1;
}
