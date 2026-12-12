/* pclose: closes a stream popen opened and answers its command's status (POSIX.1-2024). popen opens
   none, so the stream has no child whose status could be had: -1 with ECHILD, and the stream, which
   is not popen's, is left as it is. */
#include <stdio.h>
#include <errno.h>

int pclose(FILE *stream)
{
    (void)stream;
    errno = ECHILD;
    return -1;
}
