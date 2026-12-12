/* getc_unlocked: getc without taking the stream's lock (POSIX.1-2024 getc_unlocked, docs/libc.md
   § Stream locks). No lock is ever taken, so it is getc. */
#include <stdio.h>

int getc_unlocked(FILE *stream)
{
    return getc(stream);
}
