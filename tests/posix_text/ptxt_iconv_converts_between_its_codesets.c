// `iconv` between UTF-8, UTF-16, UTF-32, ISO-8859-1 and ASCII: each line is its answer, errno, the
// input bytes left, the output room left and the bytes written. A character the target does not
// hold becomes '?' and is counted; an ASCII byte above 0x7F is EILSEQ (84) after what came before
// it was converted; no room is E2BIG (7), in each target form, the character it stopped at unread;
// input ending within a character is EINVAL (22)
// (POSIX.1-2024 iconv).
#include "test.h"
#include "text_prelude.h"
#include "posix_prelude.h"
#include <iconv.h>
static void conv(const char *to, const char *from, const char *in, size_t n, size_t room) {
    char out[16];
    char *ip = (char *)in, *op = out;
    size_t il = n, ol = room, r;
    iconv_t cd = iconv_open(to, from);
    errno = 0; r = iconv(cd, &ip, &il, &op, &ol);
    pd(r == (size_t)-1 ? -1 : (int)r); pd(errno); pd(il); pd(ol); pb(out, room - ol);
    iconv_close(cd);
}
int main(void) {
    conv("UTF-16BE", "UTF-8", "a\xc3\xa9\xe2\x82\xac", 6, 16);
    conv("UTF-16LE", "UTF-8", "\xf0\x9f\x98\x80", 4, 16);
    conv("UTF-8", "UTF-16LE", "\x3d\xd8\x00\xde", 4, 16);
    conv("UTF-32BE", "utf-8", "\xe2\x82\xac", 3, 16);
    conv("UTF-8", "UTF-32LE", "\xac\x20\x00\x00", 4, 16);
    conv("ISO-8859-1", "UTF-8", "\xc3\xa9\xe2\x82\xac", 5, 16);
    conv("US-ASCII", "ISO-8859-1", "a\xe9", 2, 16);
    conv("UTF-8", "ISO-8859-1", "\xe9", 1, 16);
    conv("", "ANSI_X3.4-1968", "a\x80", 2, 16);
    conv("UTF-16BE", "ASCII", "ab", 2, 3);
    conv("UTF-16BE", "UTF-8", "a\xe2\x82", 3, 16);
    conv("UTF-16BE", "UTF-32LE", "\xff\xff\x10\x00", 4, 16);
    conv("UTF-32LE", "UTF-8", "A", 1, 16);
    conv("UTF-16LE", "UTF-16BE", "\x20\xac", 2, 16);
    conv("UTF-8", "ISO-8859-1", "a\xe9", 2, 2);
    conv("ASCII", "UTF-8", "ab", 2, 1);
    conv("UTF-16BE", "UTF-8", "\xf0\x9f\x98\x80", 4, 3);
    conv("UTF-32BE", "ASCII", "ab", 2, 6);
    return 0;
}
