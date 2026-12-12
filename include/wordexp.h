/* POSIX.1-2024's wordexp.h (docs/libc.md § Directories): a string's words expanded as a shell
   expands them. The flags and the failures have Linux's values. wordexp and wordfree are each a
   member of the library. */
#ifndef _WORDEXP_H
#define _WORDEXP_H

#ifndef __YALIBC_SIZE_T
#define __YALIBC_SIZE_T
typedef @SIZE_TYPE@ size_t;
#endif

/* What wordexp made: we_wordc words at we_wordv, after the we_offs null pointers WRDE_DOOFFS asks
   for, a null pointer after the last. The last member is wordexp's own: how many pointers it
   reserved, which wordfree and a WRDE_APPEND call read. */
typedef struct {
    size_t we_wordc;
    char **we_wordv;
    size_t we_offs;
    size_t __we_reserved;
} wordexp_t;

#define WRDE_DOOFFS 0x01
#define WRDE_APPEND 0x02
#define WRDE_NOCMD 0x04
#define WRDE_REUSE 0x08
#define WRDE_SHOWERR 0x10
#define WRDE_UNDEF 0x20

#define WRDE_NOSPACE 1
#define WRDE_BADCHAR 2
#define WRDE_BADVAL 3
#define WRDE_CMDSUB 4
#define WRDE_SYNTAX 5

int wordexp(const char *restrict words, wordexp_t *restrict pwordexp, int flags);
void wordfree(wordexp_t *pwordexp);

#endif
