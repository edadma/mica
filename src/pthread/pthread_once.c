/* pthread_once: calls init_routine, with no arguments, the first time it is called with
   once_control, and never again through that control; answers 0 (POSIX.1-2024). The control is
   marked before init_routine is called, as call_once marks its flag, so a call with the same control
   from within init_routine, which on a system of many threads would wait for itself, calls nothing.
   A cancellation acted on within init_routine ends the program, so no later call can see it. */
#include <pthread.h>

int pthread_once(pthread_once_t *once_control, void (*init_routine)(void))
{
    if (*once_control == 0) {
        *once_control = 1;
        init_routine();
    }
    return 0;
}
