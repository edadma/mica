/* umask: the file mode creation mask set to the permission bits of cmask (POSIX.1-2024 umask,
   docs/libc.md § Descriptors); answers the mask before. open and creat take its bits off the mode of
   a file they create. It cannot fail. */
#include <sys/stat.h>
#include "__fd.h"

mode_t umask(mode_t cmask)
{
    mode_t old = __yalibc_umask;

    __yalibc_umask = cmask & 0777;
    return old;
}
