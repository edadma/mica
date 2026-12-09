// `\` makes the next character ordinary, `*` among them; a trailing `\` is itself; FNM_NOESCAPE makes
// `\` ordinary, in brackets too. FNM_CASEFOLD, and FNM_IGNORECASE its other name, match letters of
// either case, in ranges and classes as well; a negated set stays negated.
#include "test.h"
#include "posix_prelude.h"
#include "fnmatch_prelude.h"
int main(void) {
    int n = FNM_NOESCAPE, c = FNM_CASEFOLD;
    m("\\*", "*", 0); m("\\*", "a", 0); m("\\*", "\\abc", n); m("\\*", "*", n); m("a\\", "a\\", 0); m("a\\", "a", 0); m("\\a", "a", 0); nl();
    m("[\\]]", "\\]", n); m("\\\\", "\\", 0); m("\\[a]", "[a]", 0); nl();
    m("ABC", "abc", c); m("ABC", "abc", 0); m("[a-c]", "B", c); m("[A-C]", "b", c); m("[[:upper:]]", "q", c); m("[[:lower:]]", "Q", c); nl();
    m("a*", "AXY", FNM_IGNORECASE); m("[!a]", "A", c); m("a?C", "AbC", c); m("[!a-z]", "Q", c); nl();
    return 0;
}
