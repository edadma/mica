/* pthread_setconcurrency: tells the implementation the concurrency level the program wants, and
   answers 0 (POSIX.1-2008; POSIX.1-2024 has removed the function). The level is a hint: it is kept
   for pthread_getconcurrency and changes nothing, there being one thread. A negative level answers
   EINVAL, the level kept as it was. */
#include <errno.h>
#include "__pthread.h"

int pthread_setconcurrency(int new_level)
{
    if (new_level < 0)
        return EINVAL;
    __yalibc_pthread_concurrency = new_level;
    return 0;
}
