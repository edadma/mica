/* getrlimit: stores a resource's soft and hard limits and answers 0 (POSIX.1-2024). Nothing limits
   any of the seven resources: RLIM_INFINITY for both. A resource that is none of them is -1 with
   EINVAL. */
#include <sys/resource.h>
#include <errno.h>

int getrlimit(int resource, struct rlimit *rlp)
{
    if (resource < RLIMIT_CORE || resource > RLIMIT_AS) {
        errno = EINVAL;
        return -1;
    }
    rlp->rlim_cur = RLIM_INFINITY;
    rlp->rlim_max = RLIM_INFINITY;
    return 0;
}
