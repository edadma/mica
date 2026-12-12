/* The one thread's cancelability: enabled and deferred, with no request pending, as a thread
   starts (POSIX.1-2024 XSH 2.9.5). */
#include "__pthread.h"

struct __yalibc_pthread_cancel_state __yalibc_pthread_cancel;
