/* POSIX.1-2024's dlfcn.h (docs/libc.md § Databases and loading): dynamic loading, for a program image
   that is linked whole and keeps no symbol table. dlopen of a null file answers the one handle there
   is, the running image's; of any file a null pointer, no object being found. dlsym finds no symbol,
   dladdr no object, and dlerror gives the last failure's message once. A port that loads objects
   supplies the five functions and __yalibc_dlerr together. Each function is its own member of
   libc.b8a. */
#ifndef _DLFCN_H
#define _DLFCN_H

/* What dladdr tells of an address. */
typedef struct {
    const char *dli_fname; /* the path name of the mapped object */
    void *dli_fbase;       /* where the object is mapped */
    const char *dli_sname; /* the symbol's name, or a null pointer */
    void *dli_saddr;       /* the symbol's address, or a null pointer */
} Dl_info_t;

/* dlopen's mode: one of RTLD_LAZY and RTLD_NOW, or'ed with one of RTLD_GLOBAL and RTLD_LOCAL. */
#define RTLD_LAZY 1
#define RTLD_NOW 2
#define RTLD_GLOBAL 0x100
#define RTLD_LOCAL 0

int dladdr(const void *restrict addr, Dl_info_t *restrict dlip);
int dlclose(void *handle);
char *dlerror(void);
void *dlopen(const char *file, int mode);
void *dlsym(void *restrict handle, const char *restrict name);

#endif
