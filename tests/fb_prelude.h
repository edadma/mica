/* What mathhost/'s programs share: a float result printed as its bits, eight hexadecimal digits with
   the sign's first, read a byte at a time so that no integer type's width matters — the same lines on
   a port and on an LP64 host — then errno, which is set back to 0. Any NaN prints as `nan`, its sign
   and payload being the host's. T(e) prints e's text and its value. */
#include <stdio.h>
#include <math.h>
#include <errno.h>

static void fb_p(const char *what, float r)
{
    union {
        float f;
        unsigned char b[4];
    } v;

    v.f = r;
    if (r != r)
        printf("%s nan %d\n", what, errno);
    else
        printf("%s %02x%02x%02x%02x %d\n", what, v.b[3], v.b[2], v.b[1], v.b[0], errno);
    errno = 0;
}

#define T(e) fb_p(#e, (e))
