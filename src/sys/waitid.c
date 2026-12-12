/* waitid: waits for a child idtype and id name to change state in a way options asks for and stores
   what happened in infop (POSIX.1-2024). An idtype that is none of P_ALL, P_PID and P_PGID, options
   asking for none of WEXITED, WSTOPPED and WCONTINUED, or options with any bit that is not theirs,
   WNOHANG's or WNOWAIT's, is -1 with EINVAL. The process has no child and can make none: otherwise
   -1 with ECHILD, WNOHANG or not, nothing stored. */
#include <sys/wait.h>
#include <errno.h>

int waitid(idtype_t idtype, id_t id, siginfo_t *infop, int options)
{
    (void)id;
    (void)infop;
    if ((idtype != P_ALL && idtype != P_PID && idtype != P_PGID) || !(options & (WEXITED | WSTOPPED | WCONTINUED)) ||
            options & ~(WEXITED | WSTOPPED | WCONTINUED | WNOHANG | WNOWAIT))
        errno = EINVAL;
    else
        errno = ECHILD;
    return -1;
}
