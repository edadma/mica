/* POSIX.1-2024's glob.h (docs/libc.md § Directories): the path names a shell pattern matches. The
   flags and the failures have Linux's values. glob and globfree are each a member of the library. */
#ifndef _GLOB_H
#define _GLOB_H

#ifndef __YALIBC_SIZE_T
#define __YALIBC_SIZE_T
typedef @SIZE_TYPE@ size_t;
#endif

/* What glob found: gl_pathc path names at gl_pathv, after the gl_offs null pointers GLOB_DOOFFS asks
   for, a null pointer after the last. The last member is glob's own: how many pointers it reserved,
   which globfree and a GLOB_APPEND call read. */
typedef struct {
    size_t gl_pathc;
    char **gl_pathv;
    size_t gl_offs;
    size_t __gl_reserved;
} glob_t;

#define GLOB_ERR 0x01
#define GLOB_MARK 0x02
#define GLOB_NOSORT 0x04
#define GLOB_DOOFFS 0x08
#define GLOB_NOCHECK 0x10
#define GLOB_APPEND 0x20
#define GLOB_NOESCAPE 0x40

#define GLOB_NOSPACE 1
#define GLOB_ABORTED 2
#define GLOB_NOMATCH 3

int glob(const char *restrict pattern, int flags, int (*errfunc)(const char *epath, int eerrno), glob_t *restrict pglob);
void globfree(glob_t *pglob);

#endif
