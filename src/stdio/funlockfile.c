/* funlockfile: gives back one taking of the lock of file (POSIX.1-2024 funlockfile, docs/libc.md
   § Stream locks). The one thread's locks are not kept, so nothing is done. */
#include <stdio.h>

void funlockfile(FILE *file)
{
    (void)file;
}
