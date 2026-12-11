/* getdelim: the bytes of stream up to and including the first delimiter — (unsigned char)delimiter —
   or to the end of the file, stored at *lineptr with a NUL after them (POSIX.1-2024 getdelim,
   docs/libc.md § POSIX input and output). The buffer is taken from malloc when *lineptr is null,
   whatever *n says, and grown with realloc, by half again and 16 bytes, whenever the bytes and the NUL
   would not fit, never past SSIZE_MAX bytes and the NUL; *lineptr and *n follow it. Answers the
   bytes stored, the delimiter counted and the NUL not; or -1: at the end of the file before any byte, with *lineptr left as it was; on a failed read; or with
   the error indicator set and errno EINVAL for a null lineptr or n, ENOMEM when the buffer cannot
   grow, and EOVERFLOW when the count would pass SSIZE_MAX. */
#include <errno.h>
#include <stdlib.h>
#include "__stdio.h"

/* SSIZE_MAX: ssize_t is the signed type of size_t's width. */
#define MOST ((size_t)-1 >> 1)

ssize_t getdelim(char **restrict lineptr, size_t *restrict n, int delimiter, FILE *restrict f)
{
    size_t k = 0;
    int c;

    if (!lineptr || !n) {
        errno = EINVAL;
        goto fail;
    }
    for (;;) {
        c = fgetc(f);
        if (c == EOF) {
            if (!k || !(f->flags & __YALIBC_EOF))
                return -1;
            break;
        }
        if (k == MOST) {
            errno = EOVERFLOW;
            goto fail;
        }
        if (!*lineptr || k + 2 > *n) {
            size_t have = *lineptr ? *n : 0, want = have + have / 2 + 16;
            char *p;

            if (want > MOST + 1)
                want = MOST + 1;
            if (want < k + 2)
                want = k + 2;
            p = realloc(*lineptr, want);
            if (!p)
                goto fail;
            *lineptr = p;
            *n = want;
        }
        (*lineptr)[k++] = (char)c;
        if (c == (unsigned char)delimiter)
            break;
    }
    (*lineptr)[k] = '\0';
    return (ssize_t)k;

fail:
    f->flags |= __YALIBC_ERR;
    return -1;
}
