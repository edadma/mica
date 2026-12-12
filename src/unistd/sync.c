/* sync: every file's waiting writes scheduled (POSIX.1-2024 sync, docs/libc.md § Descriptors). The
   system holds no write back, so there is nothing to do. */
#include <unistd.h>

void sync(void)
{
}
