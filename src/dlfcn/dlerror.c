/* dlerror: the message of the last dlopen, dlsym or dlclose that failed since dlerror was last called
   (POSIX.1-2024 dlerror, docs/libc.md § Databases and loading), or a null pointer where none has. The
   message is given once: the call after answers a null pointer. */
#include <dlfcn.h>

extern const char *__yalibc_dlerr;

char *dlerror(void)
{
    const char *s = __yalibc_dlerr;

    __yalibc_dlerr = 0;
    return (char *)s;
}
