/* open_wmemstream: a wide-oriented stream that writes into memory it takes from malloc and grows
   (POSIX.1-2024 open_wmemstream). The memory holds wide characters, and the position, the length and
   the published size count them: the stream core hands the memory the multibyte characters every wide
   function writes, a byte at a time, and the writer here turns each completed one back into its wide
   character and stores it at the position, so the buffer is current after every write and a move
   counts wide characters. A write past the end of the contents moves the end, any gap a move left
   filled with null wide characters, and the contents are always followed by a null wide character
   that is not counted. The buffer and its size are published at *bufp and *sizep from the start and
   after every write, move and close — the size the smaller of the position and the length — so they
   are as POSIX has them after each fflush and at fclose; after fclose the buffer is the caller's to
   free. Answers the stream, or NULL with errno set: EINVAL for a null bufp or sizep, EMFILE when
   every slot of the table is taken, ENOMEM when malloc fails. */
#include <errno.h>
#include <stdlib.h>
#include "__stdio.h"

/* The multibyte character each slot's memory has in part, initial between characters. */
static mbstate_t states[FOPEN_MAX];

/* Stores c at m's position and moves it on, the memory grown by half again when it must grow at all
   and the gap a move past the end left filled with null wide characters; answers 0, or -1 with ENOMEM
   when the heap has no room or a size_t cannot count the bytes. */
static int store(struct __yalibc_mem *m, wchar_t c)
{
    wchar_t *base = (wchar_t *)(void *)m->base;
    size_t limit = (size_t)-1 / sizeof(wchar_t);

    if (m->pos >= limit - 1) {
        errno = ENOMEM;
        return -1;
    }
    if (m->pos + 2 > m->cap) {
        size_t need = m->pos + 2;
        size_t more = need + need / 2;

        if (more < need || more > limit)
            more = need;
        base = realloc(base, more * sizeof(wchar_t));
        if (!base) {
            more = need;
            base = realloc(m->base, more * sizeof(wchar_t));
            if (!base)
                return -1;
        }
        m->base = (unsigned char *)(void *)base;
        m->cap = more;
    }
    while (m->end < m->pos)
        base[m->end++] = 0;
    base[m->pos++] = c;
    if (m->pos > m->end) {
        m->end = m->pos;
        base[m->end] = 0;
    }
    return 0;
}

/* Takes the n bytes at p, storing each wide character they complete; a sequence no character has
   fails with EILSEQ, the memory's state made initial. */
static __YALIBC_SYS_INT wide_write(struct __yalibc_mem *m, const void *p, __YALIBC_SYS_UINT n)
{
    mbstate_t *st = &states[m - __yalibc_mems];
    const char *b = p;
    __YALIBC_SYS_UINT i;

    for (i = 0; i < n; i++) {
        wchar_t c;
        size_t r = mbrtowc(&c, b + i, 1, st);

        if (r == (size_t)-2)
            continue;
        if (r == (size_t)-1) {
            st->__need = 0;
            return -1;
        }
        if (store(m, c))
            return -1;
    }
    return (__YALIBC_SYS_INT)n;
}

FILE *open_wmemstream(wchar_t **bufp, size_t *sizep)
{
    struct __yalibc_mem *m;
    wchar_t *base;
    FILE *f;

    if (!bufp || !sizep) {
        errno = EINVAL;
        return NULL;
    }
    f = __yalibc_mem_open(__YALIBC_W | __YALIBC_WIDE);
    if (!f)
        return NULL;
    base = malloc(sizeof(wchar_t));
    if (!base) {
        f->flags = 0;
        return NULL;
    }
    *base = 0;
    f->state.__need = 0;
    m = &__yalibc_mems[f - __yalibc_files];
    states[f - __yalibc_files].__need = 0;
    m->base = (unsigned char *)(void *)base;
    m->cap = 1;
    m->bufp = (char **)(void *)bufp;
    m->sizep = sizep;
    m->kind = __YALIBC_MEM_GROW | __YALIBC_MEM_WIDE;
    __yalibc_mem_wide = wide_write;
    *bufp = base;
    *sizep = 0;
    return f;
}
