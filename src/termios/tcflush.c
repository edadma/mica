/* tcflush: throws away what the terminal fildes has received and not handed over, or been given
   and not sent (POSIX.1-2024 tcflush, docs/libc.md § Terminals). No system stub reaches a terminal's
   queues, so it answers -1 each time: errno EBADF for an fd that is not open, ENOTTY for one that is
   no terminal, and for a terminal EINVAL where queue_selector is none of TCIFLUSH, TCOFLUSH and
   TCIOFLUSH, else ENOSYS. */
#include <errno.h>
#include <termios.h>
#include <unistd.h>

int tcflush(int fildes, int queue_selector)
{
    if (isatty(fildes))
        errno = queue_selector < TCIFLUSH || queue_selector > TCIOFLUSH ? EINVAL : ENOSYS;
    return -1;
}
