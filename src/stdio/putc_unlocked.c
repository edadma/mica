/* putc_unlocked: putc without taking the stream's lock (POSIX.1-2024 putc_unlocked).
No lock is ever taken, so it is putc. */
#include <stdio.h>

int putc_unlocked(int c, FILE *stream)
{
    return putc(c, stream);
}
