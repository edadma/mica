/* dlsym: the address of a symbol (POSIX.1-2024 dlsym, docs/libc.md § Databases and loading). The
   image keeps no symbol table, so no name is found: a null pointer, with a message left for dlerror —
   one for the running image's handle, another for a handle dlopen never gave. */
#include <dlfcn.h>

extern const char *__yalibc_dlerr;

void *dlsym(void *restrict handle, const char *restrict name)
{
    (void)name;
    __yalibc_dlerr = handle == (void *)&__yalibc_dlerr ? "symbol not found" : "invalid handle";
    return 0;
}
