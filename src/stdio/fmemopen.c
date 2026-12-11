/* fmemopen: a stream over the max_size bytes at buf (POSIX.1-2024 fmemopen, docs/libc.md § Memory
   streams), opened as mode says — r reads, w writes, a appends, and a + anywhere after the first letter
   does both; a b changes nothing. Reads stop at the end of the contents, which is max_size for r and
   r+, 0 for w and w+, whose first byte is made a NUL, and for a and a+ the first NUL within max_size,
   or max_size when there is none, where the position starts too. A write that moves the end of the
   contents writes a NUL after it where it fits; the memory never grows, so a write past it is short.
   With buf null the max_size bytes come from malloc, freed when the stream is closed, and only a
   mode with + is taken. max_size may be 0: every read is at the end and every write fails. Answers
   the stream, or NULL with errno set: EINVAL for a mode starting with none of r, w and a or a null buf
   without +, EMFILE when every slot of the table is taken, ENOMEM when malloc fails. */
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include "__stdio.h"

FILE *fmemopen(void *restrict buf, size_t max_size, const char *restrict mode)
{
    unsigned flags;
    unsigned char *base = buf, *z;
    struct __yalibc_mem *m;
    const char *s = mode;
    FILE *f;
    int plus = 0;

    if (*s == 'r')
        flags = __YALIBC_R;
    else if (*s == 'w' || *s == 'a')
        flags = __YALIBC_W;
    else {
        errno = EINVAL;
        return NULL;
    }
    while (*++s)
        if (*s == '+')
            plus = 1;
    if (plus)
        flags = __YALIBC_R | __YALIBC_W;
    else if (!buf) {
        errno = EINVAL;
        return NULL;
    }
    f = __yalibc_mem_open(flags);
    if (!f)
        return NULL;
    m = &__yalibc_mems[f - __yalibc_files];
    if (!buf) {
        base = malloc(max_size);
        if (!base) {
            f->flags = 0;
            return NULL;
        }
        m->kind = __YALIBC_MEM_OWN;
        if (max_size)
            *base = 0;
    }
    m->base = base;
    m->cap = max_size;
    if (*mode == 'r')
        m->end = max_size;
    else if (*mode == 'w') {
        if (max_size)
            *base = 0;
    } else {
        m->kind |= __YALIBC_MEM_APPEND;
        z = memchr(base, 0, max_size);
        m->end = m->pos = z ? (size_t)(z - base) : max_size;
    }
    return f;
}
