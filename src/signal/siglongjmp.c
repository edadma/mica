/* siglongjmp: longjmp to the sigsetjmp call that filled env, first making the mask of blocked
   signals the one that call saved, where its savemask was not 0 (POSIX.1-2024). A pending signal
   the restored mask lets through is delivered before the jump. sigsetjmp is the port's (it reads
   SP and its own return address, as setjmp does) and leaves the saving of the mask to
   __yalibc_sigsetjmp. */
#include <setjmp.h>
#include <signal.h>

void siglongjmp(sigjmp_buf env, int val)
{
    if (env[0].__saved)
        pthread_sigmask(SIG_SETMASK, &env[0].__mask, 0);
    longjmp(env[0].__jmp, val);
}
