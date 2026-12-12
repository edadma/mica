/* getentropy: -1 with errno ENOSYS, POSIX.1-2024's "the system does not provide the necessary
   source of entropy" — no port's stub gives random bytes — and EINVAL first for a length past
   GETENTROPY_MAX. The buffer is left alone. A port with a source replaces it (README.md
   § Porting). */
#include <unistd.h>
#include <limits.h>
#include <errno.h>

int getentropy(void *buffer, size_t length)
{
    (void)buffer;
    errno = length > GETENTROPY_MAX ? EINVAL : ENOSYS;
    return -1;
}
