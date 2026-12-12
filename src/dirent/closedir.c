/* closedir: the directory stream ended: its descriptor closed and its memory freed (POSIX.1-2024
   closedir, docs/libc.md § Directories). Answers close's answer: 0, or -1 with errno set; the stream
   is gone either way. */
#include <dirent.h>
#include <stdlib.h>
#include <unistd.h>
#include "__dir.h"

int closedir(DIR *d)
{
    int r = close(d->fd);

    free(d);
    return r;
}
