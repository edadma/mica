// FNM_PATHNAME: `*`, `?` and a bracket never take a '/', which a '/' of the pattern alone matches;
// without it '/' is ordinary. FNM_PERIOD: a leading '.' is matched by a '.' of the pattern alone, and
// is leading at the start, or after a '/' only with FNM_PATHNAME too.
#include "test.h"
#include "posix_prelude.h"
#include "fnmatch_prelude.h"
int main(void) {
    int p = FNM_PATHNAME, d = FNM_PERIOD;
    m("*", "a/b", 0); m("*", "a/b", p); m("a*b", "a/b", 0); m("a*b", "a/b", p); m("a?b", "a/b", p); m("a[/]b", "a/b", 0); m("a[/]b", "a/b", p); nl();
    m("a/*", "a/b", p); m("*/*", "a/b", p); m("*/b", "a/c/b", p); m("*/*/b", "a/c/b", p); m("a*", "ab/", p); nl();
    m("*", ".a", d); m("*", ".a", 0); m(".*", ".a", d); m("?a", ".a", d); m("[.]a", ".a", d); m("a*", "a.b", d); nl();
    m("a/*", "a/.b", d); m("a/*", "a/.b", p | d); m("a/.*", "a/.b", p | d); m("*.c", ".c", d); m("a/?b", "a/.b", p | d); m("a/[!x]b", "a/.b", p | d); nl();
    return 0;
}
