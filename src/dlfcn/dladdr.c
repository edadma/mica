/* dladdr: the object and symbol an address lies in (POSIX.1-2024 dladdr, docs/libc.md § Databases and
   loading). The image keeps no symbol information, so no address is matched: 0, with *dlip left as it
   was and no message for dlerror. */
#include <dlfcn.h>

int dladdr(const void *restrict addr, Dl_info_t *restrict dlip)
{
    (void)addr;
    (void)dlip;
    return 0;
}
