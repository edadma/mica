// `?` takes exactly one character and `*` any run, the empty one too, the shortest that lets the rest
// match; an ordinary character matches itself alone, an empty pattern only the empty string; stars in
// a row are one; the flags' values are Linux's.
#include "test.h"
#include "posix_prelude.h"
#include "fnmatch_prelude.h"
int main(void) {
    m("abc", "abc", 0); m("abc", "abd", 0); m("a?c", "abc", 0); m("a?c", "ac", 0); m("*", "", 0); m("*", "abc", 0); nl();
    m("a*c", "ac", 0); m("a*c", "abbbc", 0); m("a*c", "abcd", 0); m("*.c", "x.c", 0); m("*b*d", "abcbd", 0); nl();
    m("", "", 0); m("", "a", 0); m("a", "", 0); m("**a", "a", 0); m("a*b*c", "aXbYbZc", 0); m("a*b*c", "aXbYbZ", 0); m("?", "", 0); nl();
    pd(FNM_NOMATCH); pd(FNM_PATHNAME); pd(FNM_NOESCAPE); pd(FNM_PERIOD); pd(FNM_CASEFOLD); pd(FNM_IGNORECASE); nl();
    return 0;
}
