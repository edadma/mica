// A null pointer is `.` for both. `basename` answers a pointer into its argument and writes a NUL over
// its first trailing '/'; `dirname` answers its argument, cut by a NUL after the directory, the '/'s
// between it and the last component gone; neither touches a string it need not change.
#include "test.h"
#include "posix_prelude.h"
#include <libgen.h>
int main(void) {
    char a[] = "/usr/lib", b[] = "usr/", c[] = "a//b//", d[] = "/x", e[] = "usr", *r;
    ps(basename(NULL)); ps(dirname(NULL)); nl();
    r = basename(a); pd((int16_t)(r - a)); ps(a); nl();
    r = basename(b); pd((int16_t)(r - b)); pd(strlen(b)); pd(b[3]); pd(b[4]); nl();
    r = dirname(c); pd((int16_t)(r - c)); ps(c); pd(c[1]); pd(c[2]); nl();
    r = dirname(d); ps(r); pd(r == d); ps(d); nl();
    r = basename(e); pd(r == e); ps(e); r = dirname(e); ps(r); ps(e); nl();
    return 0;
}
