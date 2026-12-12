/* setrlimit: sets a resource's soft and hard limits (POSIX.1-2024). Both are RLIM_INFINITY and
   setting them to that changes nothing and answers 0. A resource that is none of the seven, or a
   soft limit above the hard one, is -1 with EINVAL. Any limit lower than none could not be held to,
   since nothing here counts what a program uses: -1 with ENOSYS, the limits as they were. */
#include <sys/resource.h>
#include <errno.h>

int setrlimit(int resource, const struct rlimit *rlp)
{
    int e = 0;

    if (resource < RLIMIT_CORE || resource > RLIMIT_AS || rlp->rlim_cur > rlp->rlim_max)
        e = EINVAL;
    else if (rlp->rlim_cur != RLIM_INFINITY)
        e = ENOSYS;
    if (e) {
        errno = e;
        return -1;
    }
    return 0;
}
