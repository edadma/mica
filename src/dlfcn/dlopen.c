/* dlopen: the handle of an object (POSIX.1-2024 dlopen, docs/libc.md § Databases and loading). A null
   file names the running image, whose handle is answered whatever the mode; any other file is not
   found, the image being the only object, and answers a null pointer with a message left for
   dlerror. */
#include <dlfcn.h>

extern const char *__yalibc_dlerr;

void *dlopen(const char *file, int mode)
{
    (void)mode;
    if (!file) return &__yalibc_dlerr;
    __yalibc_dlerr = "object not found";
    return 0;
}
