/* __yalibc_mem_open: what fmemopen, open_memstream and open_wmemstream share (POSIX.1-2024).
   A memory stream is a slot of the stream table like any other, unbuffered, whose fd is -1 - its slot;
   the stream core reaches its file through __yalibc_write, __yalibc_read, __yalibc_lseek and __yalibc_close,
   and the first memory stream puts this member's four in their place. They serve a negative fd from
   the slot's memory, __yalibc_mems, as the stubs serve a file — a write at the position, a read up to
   the end of the contents, a move anywhere the memory allows — and hand any other fd to the stub. So
   ftell, fseek, ungetc, the update rules and the formatted functions are the stream core's own. */
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include "__port.h"
#include "__stdio.h"

struct __yalibc_mem __yalibc_mems[FOPEN_MAX];

__YALIBC_SYS_INT (*__yalibc_mem_wide)(struct __yalibc_mem *m, const void *p, __YALIBC_SYS_UINT n);

/* An open_memstream's buffer and size where its caller asked: the size is the smaller of the
   position and the length of the contents (POSIX.1-2024 open_memstream). An open_wmemstream's are
   published the same way, its counts being wide characters and its caller's pointer a wchar_t *,
   stored as the bytes of the pointer since every object pointer here has one representation. */
static void publish(struct __yalibc_mem *m)
{
    if (m->kind & __YALIBC_MEM_GROW) {
        memcpy(m->bufp, &m->base, sizeof m->base);
        *m->sizep = m->pos < m->end ? m->pos : m->end;
    }
}

/* Puts n bytes at the position — at the end for fmemopen's a — moving the end of the contents past
   them, with a NUL after the contents where it fits. fmemopen's memory takes what fits, and once full
   answers -1 with ENOSPC; open_memstream's grows, by half again when it must grow at all, the gap a
   move past the end left filled with NULs, and answers -1 with ENOMEM when the heap has no room. */
static __YALIBC_SYS_INT mem_write(__YALIBC_SYS_INT fd, const void *p, __YALIBC_SYS_UINT n)
{
    struct __yalibc_mem *m;

    if (fd >= 0)
        return _write(fd, p, n);
    m = &__yalibc_mems[-1 - fd];
    if (m->kind & __YALIBC_MEM_WIDE) {
        __YALIBC_SYS_INT r = __yalibc_mem_wide(m, p, n);

        publish(m);
        return r;
    }
    if (m->kind & __YALIBC_MEM_APPEND)
        m->pos = m->end;
    if (m->kind & __YALIBC_MEM_GROW) {
        size_t need = m->pos + n + 1;

        if (need <= m->pos) {
            errno = ENOMEM;
            return -1;
        }
        if (need > m->cap) {
            size_t more = need + need / 2;
            unsigned char *b;

            if (more < need)
                more = need;
            b = realloc(m->base, more);
            if (!b) {
                more = need;
                b = realloc(m->base, more);
                if (!b)
                    return -1;
            }
            m->base = b;
            m->cap = more;
        }
        if (m->pos > m->end)
            memset(m->base + m->end, 0, m->pos - m->end);
    } else {
        if (n > m->cap - m->pos)
            n = (__YALIBC_SYS_UINT)(m->cap - m->pos);
        if (!n) {
            errno = ENOSPC;
            return -1;
        }
    }
    memcpy(m->base + m->pos, p, n);
    m->pos += n;
    if (m->pos > m->end) {
        m->end = m->pos;
        if (m->end < m->cap)
            m->base[m->end] = 0;
    }
    publish(m);
    return (__YALIBC_SYS_INT)n;
}

/* Takes up to n bytes from the position, none at or past the end of the contents. */
static __YALIBC_SYS_INT mem_read(__YALIBC_SYS_INT fd, void *p, __YALIBC_SYS_UINT n)
{
    struct __yalibc_mem *m;

    if (fd >= 0)
        return _read(fd, p, n);
    m = &__yalibc_mems[-1 - fd];
    if (m->pos >= m->end)
        return 0;
    if (n > m->end - m->pos)
        n = (__YALIBC_SYS_UINT)(m->end - m->pos);
    memcpy(p, m->base + m->pos, n);
    m->pos += n;
    return (__YALIBC_SYS_INT)n;
}

/* Moves the position to offset from the start, the position or the end of the contents, and answers
   it: -1 with EINVAL for a whence of none of the three or a position below 0, or past the memory of an
   fmemopen (POSIX.1-2024 fmemopen) or past what a size_t counts for an open_memstream. */
static long mem_lseek(__YALIBC_SYS_INT fd, long offset, __YALIBC_SYS_INT whence)
{
    struct __yalibc_mem *m;

    if (fd >= 0)
        return _lseek(fd, offset, whence);
    m = &__yalibc_mems[-1 - fd];
    if (whence == SEEK_CUR)
        offset += (long)m->pos;
    else if (whence == SEEK_END)
        offset += (long)m->end;
    else if (whence != SEEK_SET)
        offset = -1L;
    if (offset < 0 || (unsigned long)offset > (m->kind & __YALIBC_MEM_GROW ? (unsigned long)(size_t)-1 : (unsigned long)m->cap)) {
        errno = EINVAL;
        return -1L;
    }
    m->pos = (size_t)offset;
    publish(m);
    return offset;
}

/* Lets the memory go: fmemopen's own is freed, and open_memstream's is published a last time, its
   caller's to free. */
static __YALIBC_SYS_INT mem_close(__YALIBC_SYS_INT fd)
{
    struct __yalibc_mem *m;

    if (fd >= 0)
        return _close(fd);
    m = &__yalibc_mems[-1 - fd];
    if (m->kind & __YALIBC_MEM_OWN)
        free(m->base);
    publish(m);
    return 0;
}

FILE *__yalibc_mem_open(unsigned flags)
{
    FILE *f = __yalibc_files;

    while (f->flags & (__YALIBC_R | __YALIBC_W))
        if (++f == __yalibc_files + FOPEN_MAX) {
            errno = EMFILE;
            return NULL;
        }
    f->flags = flags | __YALIBC_NBF;
    f->buf = &f->one;
    f->size = 1;
    f->len = 0;
    f->fd = -1 - (int)(f - __yalibc_files);
    memset(&__yalibc_mems[f - __yalibc_files], 0, sizeof(struct __yalibc_mem));
    __yalibc_write = mem_write;
    __yalibc_read = mem_read;
    __yalibc_lseek = mem_lseek;
    __yalibc_close = mem_close;
    return f;
}
