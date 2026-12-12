/* iconv: converts the characters of the *inbytesleft bytes at *inbuf into the *outbytesleft bytes at
   *outbuf, moving both pointers and counts past what it converted (POSIX.1-2024 iconv). It stops,
   answering (size_t)-1, at a byte sequence that is no character of the source codeset (EILSEQ: an
   overlong or out-of-range UTF-8 form, a surrogate alone or encoded, a byte above 0x7F in ASCII, a
   value above U+10FFFF), at a character the input ends within (EINVAL), and at a character whose
   converted form has no room (E2BIG) — the pointers left at that character each time. A character
   the target codeset does not hold is converted to '?', and the answer is the number of those. No
   codeset has a shift state, so a null inbuf or *inbuf, which asks for the initial state, does
   nothing and answers 0. A cd iconv_open did not answer is refused with EBADF. */
#include <errno.h>
#include <iconv.h>
#include <stdint.h>
#include "__iconv.h"

/* The 16-bit unit at p, little-endian where le. */
static unsigned long unit(const unsigned char *p, unsigned le)
{
    return (unsigned long)p[!le] | (unsigned long)p[le] << 8;
}

/* The character at the n bytes at p in the codeset `code`, stored at c: answers the bytes it takes,
   0 where the n bytes end within it, -1 where they begin no character. */
static int get(unsigned code, const unsigned char *p, size_t n, unsigned long *c)
{
    unsigned long v = p[0], w;
    unsigned le = 0;
    int len, i;

    switch (code) {
    case __YALIBC_ICONV_UTF8:
        if (v < 0x80)
            break;
        if (v < 0xc2 || v > 0xf4)
            return -1;
        len = v < 0xe0 ? 2 : v < 0xf0 ? 3 : 4;
        v &= 0x7fu >> len;
        for (i = 1; i < len; i++) {
            if ((size_t)i == n)
                return 0;
            if ((p[i] & 0xc0) != 0x80)
                return -1;
            v = v << 6 | (p[i] & 0x3fu);
        }
        if ((len == 3 && v < 0x800) || (len == 4 && (v < 0x10000 || v > 0x10ffff)) || (v >= 0xd800 && v < 0xe000))
            return -1;
        *c = v;
        return len;
    case __YALIBC_ICONV_ASCII:
        if (v >= 0x80)
            return -1;
        break;
    case __YALIBC_ICONV_LATIN1:
        break;
    case __YALIBC_ICONV_UTF16LE:
        le = 1;
        /* Falls through. */
    case __YALIBC_ICONV_UTF16BE:
        if (n < 2)
            return 0;
        v = unit(p, le);
        if (v >= 0xdc00 && v < 0xe000)
            return -1;
        if (v >= 0xd800 && v < 0xdc00) {
            if (n < 4)
                return 0;
            w = unit(p + 2, le);
            if (w < 0xdc00 || w >= 0xe000)
                return -1;
            *c = 0x10000 + ((v - 0xd800) << 10) + (w - 0xdc00);
            return 4;
        }
        *c = v;
        return 2;
    default:
        le = code == __YALIBC_ICONV_UTF32LE;
        if (n < 4)
            return 0;
        v = le ? unit(p, 1) | unit(p + 2, 1) << 16 : unit(p, 0) << 16 | unit(p + 2, 0);
        if (v > 0x10ffff || (v >= 0xd800 && v < 0xe000))
            return -1;
        *c = v;
        return 4;
    }
    *c = v;
    return 1;
}

/* Stores the 16-bit unit v at p, little-endian where le. */
static void store(unsigned char *p, unsigned long v, unsigned le)
{
    p[!le] = (unsigned char)v;
    p[le] = (unsigned char)(v >> 8);
}

/* The character c written in the codeset `code` into the n bytes at p: answers the bytes it took, 0
   where n is too few, -1 where the codeset does not hold it. */
static int put(unsigned code, unsigned long c, unsigned char *p, size_t n)
{
    unsigned le = 0;
    int len, i;

    switch (code) {
    case __YALIBC_ICONV_UTF8:
        len = c < 0x80 ? 1 : c < 0x800 ? 2 : c < 0x10000 ? 3 : 4;
        if (n < (size_t)len)
            return 0;
        if (len == 1) {
            p[0] = (unsigned char)c;
            return 1;
        }
        for (i = len - 1; i > 0; i--) {
            p[i] = (unsigned char)(0x80 | (c & 0x3f));
            c >>= 6;
        }
        p[0] = (unsigned char)((0xf00u >> len & 0xf0) | c);
        return len;
    case __YALIBC_ICONV_ASCII:
    case __YALIBC_ICONV_LATIN1:
        if (c >= (code == __YALIBC_ICONV_ASCII ? 0x80u : 0x100u))
            return -1;
        if (!n)
            return 0;
        p[0] = (unsigned char)c;
        return 1;
    case __YALIBC_ICONV_UTF16LE:
        le = 1;
        /* Falls through. */
    case __YALIBC_ICONV_UTF16BE:
        if (c < 0x10000) {
            if (n < 2)
                return 0;
            store(p, c, le);
            return 2;
        }
        if (n < 4)
            return 0;
        c -= 0x10000;
        store(p, 0xd800 + (c >> 10), le);
        store(p + 2, 0xdc00 + (c & 0x3ff), le);
        return 4;
    default:
        le = code == __YALIBC_ICONV_UTF32LE;
        if (n < 4)
            return 0;
        store(p + (le ? 0 : 2), c & 0xffff, le);
        store(p + (le ? 2 : 0), c >> 16, le);
        return 4;
    }
}

size_t iconv(iconv_t cd, char **restrict inbuf, size_t *restrict inbytesleft, char **restrict outbuf,
             size_t *restrict outbytesleft)
{
    unsigned long v = (unsigned long)(uintptr_t)cd;
    unsigned from, to;
    size_t changed = 0;

    if (!__YALIBC_ICONV_VALID(v)) {
        errno = EBADF;
        return (size_t)-1;
    }
    from = (unsigned)v >> 4 & 7u;
    to = (unsigned)v & 7u;
    if (!inbuf || !*inbuf)
        return 0;
    while (*inbytesleft) {
        unsigned long c;
        int used = get(from, (const unsigned char *)*inbuf, *inbytesleft, &c), made;

        if (used <= 0) {
            errno = used ? EILSEQ : EINVAL;
            return (size_t)-1;
        }
        made = put(to, c, (unsigned char *)*outbuf, *outbytesleft);
        if (made < 0) {
            made = put(to, '?', (unsigned char *)*outbuf, *outbytesleft);
            if (made)
                changed++;
        }
        if (!made) {
            errno = E2BIG;
            return (size_t)-1;
        }
        *inbuf += used;
        *inbytesleft -= (size_t)used;
        *outbuf += made;
        *outbytesleft -= (size_t)made;
    }
    return changed;
}
