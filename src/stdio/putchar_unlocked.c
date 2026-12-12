/* putchar_unlocked: putchar without taking stdout's lock (POSIX.1-2024 putchar_unlocked, docs/libc.md
   § Stream locks). No lock is ever taken, so it is putchar. */
#include <stdio.h>

int putchar_unlocked(int c)
{
    return putchar(c);
}
