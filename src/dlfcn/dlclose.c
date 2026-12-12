/* dlclose: gives a handle back (POSIX.1-2024 dlclose, docs/libc.md § Databases and loading). The
   running image's handle answers 0 and stays good, the image never being unloaded; any other handle
   is not an open object's and answers -1 with a message left for dlerror. */
#include <dlfcn.h>

extern const char *__yalibc_dlerr;

int dlclose(void *handle)
{
    if (handle == (void *)&__yalibc_dlerr) return 0;
    __yalibc_dlerr = "invalid handle";
    return -1;
}
