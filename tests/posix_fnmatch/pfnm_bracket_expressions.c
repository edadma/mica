// A bracket expression: a set, a range, `!` negating, `]` first standing for itself (`[]a]`, `[!]]`),
// `-` first or last standing for itself (`[a-]`, `[-a]`), a range backwards empty, `\` escaping within
// it, a `[` with no `]` to close it matching itself, and `[.c.]` and `[=c=]` the one character.
#include "test.h"
#include "posix_prelude.h"
#include "fnmatch_prelude.h"
int main(void) {
    m("[abc]", "b", 0); m("[abc]", "d", 0); m("[a-c]", "b", 0); m("[a-c]", "d", 0); m("[!a-c]", "d", 0); m("[!a-c]", "b", 0); nl();
    m("[]a]", "]", 0); m("[]a]", "a", 0); m("[]a]", "b", 0); m("[!]]", "]", 0); m("[!]]", "x", 0); nl();
    m("[a-]", "-", 0); m("[a-]", "a", 0); m("[a-]", "b", 0); m("[-a]", "-", 0); m("[z-a]", "m", 0); nl();
    m("[\\]]", "]", 0); m("[a\\-z]", "-", 0); m("[a\\-z]", "b", 0); m("[\\!a]", "!", 0); nl();
    m("[", "[", 0); m("[ab", "[ab", 0); m("[ab", "a", 0); m("x[", "x[", 0); nl();
    m("[[.a.]]", "a", 0); m("[[=b=]]", "b", 0); m("[[=b=]]", "c", 0); m("[[.-.]a]", "-", 0); m("[[.ab.]]", "a", 0); nl();
    m("a[bc]d[!e]", "acdf", 0); m("a[bc]d[!e]", "acde", 0); nl();
    return 0;
}
