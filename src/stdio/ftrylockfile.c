/* ftrylockfile: takes the lock of file if no other thread holds it, answering 0, or answers nonzero
   (POSIX.1-2024 ftrylockfile, docs/libc.md § Stream locks). There is no other thread: 0. */
#include <stdio.h>

int ftrylockfile(FILE *file)
{
    (void)file;
    return 0;
}
