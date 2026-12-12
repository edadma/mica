/* nice: adds incr to the process's nice value, which stops at NZERO - 1, and answers the new value
   (POSIX.1-2024); an incr of 0 answers the value as it is. A negative incr would raise the
   process's priority, which takes privileges it has not: -1 with EPERM, the value unchanged. The
   value is never negative here, so a -1 answered is always the failure. */
#include <unistd.h>
#include <limits.h>
#include <errno.h>
#include "__nice.h"

int nice(int incr)
{
    if (incr < 0) {
        errno = EPERM;
        return -1;
    }
    if (incr > NZERO - 1 - __yalibc_nice)
        incr = NZERO - 1 - __yalibc_nice;
    __yalibc_nice += incr;
    return __yalibc_nice;
}
