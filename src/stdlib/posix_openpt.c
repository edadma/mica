/* posix_openpt: -1 with errno ENOSYS (POSIX.1-2024 XSH 2.3, "functionality not supported"): no
   port's stub opens a pseudo-terminal. A port with terminals replaces it with grantpt, unlockpt,
   ptsname and ptsname_r (README.md § Porting). */
#include <stdlib.h>
#include <errno.h>

int posix_openpt(int oflag)
{
    (void)oflag;
    errno = ENOSYS;
    return -1;
}
