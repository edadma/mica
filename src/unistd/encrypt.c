/* encrypt: sets errno to ENOSYS and leaves the block alone (POSIX.1-2024: "the functionality is not
   supported on this implementation"; it has no return value, so a caller sets errno to 0 first and
   reads it after). */
#include <unistd.h>
#include <errno.h>

void encrypt(char block[64], int edflag)
{
    (void)block;
    (void)edflag;
    errno = ENOSYS;
}
