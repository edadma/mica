/* unlink: the name path removed through the _unlink stub (POSIX.1-2024 unlink, docs/libc.md
   § Descriptors), a file open at an fd staying readable there until it is closed, as the host keeps
   it. Answers 0, or -1 with errno set: ENOENT for a name that is not there, EISDIR for a directory,
   and the sandbox's refusals. */
#include <unistd.h>
#include "__port.h"

int unlink(const char *path)
{
    return _unlink(path);
}
