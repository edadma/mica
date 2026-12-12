/* fseeko: fseek with an offset of type off_t, which is long here (POSIX.1-2024 fseeko, docs/libc.md
   § Positioning). */
#include <stdio.h>

int fseeko(FILE *f, off_t offset, int whence)
{
    return fseek(f, offset, whence);
}
