/* waitpid: waits for the child pid names — one, a group's, any — to change state and stores its
   status (POSIX.1-2024). Options other than WNOHANG, WUNTRACED and WCONTINUED are -1 with EINVAL.
   The process has no child and can make none, so whatever pid names there is none to wait for: -1
   with ECHILD, WNOHANG or not, nothing stored. */
#include <sys/wait.h>
#include <errno.h>

pid_t waitpid(pid_t pid, int *stat_loc, int options)
{
    (void)pid;
    (void)stat_loc;
    errno = options & ~(WNOHANG | WUNTRACED | WCONTINUED) ? EINVAL : ECHILD;
    return -1;
}
