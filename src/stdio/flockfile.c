/* flockfile: takes the lock of file for the calling thread, waiting for it and counting each taking
   (POSIX.1-2024 flockfile, docs/libc.md § Stream locks). There is one thread, which never waits and
   which nothing can tell holds a lock, so nothing is done. */
#include <stdio.h>

void flockfile(FILE *file)
{
    (void)file;
}
