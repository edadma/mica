/* system: hands command to the command processor (C99 §7.20.4.6). There is none: system(NULL) answers
   0, which says so, and any command answers -1 having run nothing, with errno EAGAIN, fork's error:
   POSIX.1-2024 has system answer -1 and set errno where no child process can be made. */
#include <stdlib.h>
#include <errno.h>

int system(const char *command)
{
    if (!command)
        return 0;
    errno = EAGAIN;
    return -1;
}
