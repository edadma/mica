/* getchar_unlocked: getchar without taking stdin's lock (POSIX.1-2024 getchar_unlocked).
No lock is ever taken, so it is getchar. */
#include <stdio.h>

int getchar_unlocked(void)
{
    return getchar();
}
