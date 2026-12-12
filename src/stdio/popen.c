/* popen: runs command in a child process with a pipe to it, and answers a stream that writes its
   input ("w") or reads its output ("r"), either with an "e" after it for a descriptor closed by
   exec (POSIX.1-2024). A mode that is none of the four is a null pointer with EINVAL. No process can
   be made to run a command: otherwise a null pointer with EAGAIN, fork's error, and no stream is
   opened. */
#include <stdio.h>
#include <errno.h>

FILE *popen(const char *command, const char *mode)
{
    (void)command;
    if ((mode[0] != 'r' && mode[0] != 'w') || (mode[1] != 0 && (mode[1] != 'e' || mode[2] != 0)))
        errno = EINVAL;
    else
        errno = EAGAIN;
    return NULL;
}
