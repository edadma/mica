/* wait: waits for a child to end and stores its status (POSIX.1-2024). The process has no child and
   can make none: -1 with ECHILD, nothing stored. */
#include <sys/wait.h>
#include <errno.h>

pid_t wait(int *stat_loc)
{
    (void)stat_loc;
    errno = ECHILD;
    return -1;
}
