/* ftello: ftell answering an off_t, which is long here (POSIX.1-2024 ftello, docs/libc.md
   § Positioning). */
#include <stdio.h>

off_t ftello(FILE *f)
{
    return ftell(f);
}
