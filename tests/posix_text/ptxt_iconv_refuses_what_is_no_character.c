// `iconv` stops with EILSEQ (84), nothing converted, at each form that is no character: UTF-8's
// overlong forms, an encoded surrogate, a value past U+10FFFF, a continuation byte alone, a lead byte
// of no form and a lead byte not continued; UTF-16's low surrogate first and high surrogate not
// followed by a low one; UTF-32's value past U+10FFFF and surrogate — and with EINVAL (22) where the
// input ends within a unit or a pair. Then the descriptors: one opened and closed, a null inbuf and
// a null *inbuf answering 0, names of no codeset refused with EINVAL, and a descriptor that is none
// refused with EBADF (9) (POSIX.1-2024 iconv, iconv_open, iconv_close).
#include "test.h"
#include "text_prelude.h"
#include "posix_prelude.h"
#include <iconv.h>
static void bad(const char *from, const char *in, size_t n) {
    char out[16];
    char *ip = (char *)in, *op = out;
    size_t il = n, ol = 16, r;
    iconv_t cd = iconv_open(from[4] == '8' ? "UTF-16BE" : "UTF-8", from);
    errno = 0; r = iconv(cd, &ip, &il, &op, &ol);
    pd(r == (size_t)-1 ? -1 : (int)r); pd(errno); pd(il); pd(ol); nl();
}
int main(void) {
    char out[4];
    char *ip = 0, *op = out;
    size_t il = 0, ol = 4;
    iconv_t cd;
    bad("UTF-8", "\xc0\x80", 2);
    bad("UTF-8", "\xe0\x80\x80", 3);
    bad("UTF-8", "\xed\xa0\x80", 3);
    bad("UTF-8", "\xf4\x90\x80\x80", 4);
    bad("UTF-8", "\xf0\x80\x80\x80", 4);
    bad("UTF-8", "\x80", 1);
    bad("UTF-8", "\xf5", 1);
    bad("UTF-8", "\xc3\x41", 2);
    bad("UTF-16BE", "\xdc\x00", 2);
    bad("UTF-16BE", "\xd8\x00\x00\x41", 4);
    bad("UTF-16BE", "\xd8\x00", 2);
    bad("UTF-16LE", "\x00", 1);
    bad("UTF-32BE", "\x00\x11\x00\x00", 4);
    bad("UTF-32BE", "\x00\x00\xd8\x00", 4);
    bad("UTF-32LE", "\x41\x00\x00", 3);
    cd = iconv_open("UTF-8", "ASCII");
    pd(cd != (iconv_t)-1); pd(iconv(cd, 0, 0, 0, 0)); pd(iconv(cd, &ip, &il, &op, &ol)); pd(iconv_close(cd)); nl();
    errno = 0; pd(iconv_open("UTF-8", "EBCDIC") == (iconv_t)-1); pd(errno);
    errno = 0; pd(iconv_open("KOI8-R", "UTF-8") == (iconv_t)-1); pd(errno);
    errno = 0; pd(iconv_open("UTF-8//IGNORE", "UTF-8") == (iconv_t)-1); pd(errno); nl();
    errno = 0; pd(iconv_close((iconv_t)-1)); pd(errno);
    errno = 0; pd(iconv_close((iconv_t)0)); pd(errno); nl();
    errno = 0; pd(iconv((iconv_t)-1, &ip, &il, &op, &ol) == (size_t)-1); pd(errno); nl();
    return 0;
}
