// Offsets past 255, and the longest string regexec takes: regoff_t is ptrdiff_t's type, so a string of
// PTRDIFF_MAX bytes is matched to its last byte, and one a byte longer, whose end no regoff_t can
// hold, is REG_ESPACE (12). The two longest strings are tried with a 16-bit int alone: with a 32-bit
// one the library's code leaves the heap too small to hold them on every build. So is "(a){110}" on the
// state machine alone: its ranks of 110 iterations' histories (src/regex/__yalibc_re_vm.c) would pass a
// 16-bit regoff_t, and it answers REG_ESPACE, which sends regexec's own choice to the backtracker.
#include "test.h"
#include "regex_prelude.h"
#include <limits.h>
#include <stdint.h>
#define E REG_EXTENDED
static char s[302];
int main(void) {
    char *b;
    memset(s, 'a', 300);
    s[300] = 'b';
    t("b", E, s, 0);
    t("(a*)b", E, s, 0);
    t("a{255}b", E, s, 0);
    // 160 iterations after 140 c's: the backtracker's stack holds 3 entries an iteration and 2 more,
    // 482 of its 512 (a 1024-entry stack, with a 32-bit int and no peephole pass, does not fit the heap)
    memset(s, 'c', 140);
    t("(a)*b", E, s, 0);
    memset(s, 'a', 140);
#if INT_MAX == 32767
    if (!rc("(a){110}", E)) { rm(s, 2, RX_VM); ps("| "); rm(s, 2, 0); regfree(&rx); }
    en();
    b = malloc((size_t)PTRDIFF_MAX + 2);
    if (!b) { ps("no memory"); en(); return 0; }
    memset(b, 'a', PTRDIFF_MAX);
    b[PTRDIFF_MAX - 1] = 'b';
    b[PTRDIFF_MAX] = '\0';
    t("b", E, b, 0);
    t("b$", E, b, 0);
    b[PTRDIFF_MAX - 1] = 'a';
    b[PTRDIFF_MAX] = 'b';
    b[PTRDIFF_MAX + 1] = '\0';
    t("b", E, b, 0);
    t("\\(b\\)\\1", 0, b, 0);
    free(b);
#else
    (void)b;
#endif
    return 0;
}
