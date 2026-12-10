// REG_NOSUB (POSIX.1-2024 regcomp): regexec reports only success or failure, ignoring nmatch and
// pmatch, so pmatch may be NULL and is left untouched. re_nsub counts the subexpressions all the same.
// Without it, nmatch 0 ignores pmatch too; nmatch short of re_nsub + 1 fills only the first nmatch
// elements; past it the extra ones are -1. re_nsub counts "\(" in a BRE and "(" in an ERE.
#include "test.h"
#include "regex_prelude.h"
#define E REG_EXTENDED
static regmatch_t m[4];
static void clear(void) { int i; for (i = 0; i < 4; i++) m[i].rm_so = m[i].rm_eo = -7; }
static void all(void) { int i; for (i = 0; i < 4; i++) { pd(m[i].rm_so); pd(m[i].rm_eo); } en(); }
static void nsub(const char *pat, int cf) { if (!rc(pat, cf)) regfree(&rx); en(); }
int main(void) {
    rc("(a)(b)", E | REG_NOSUB); en();
    pd(regexec(&rx, "ab", 0, NULL, 0)); pd(regexec(&rx, "ab", 0, NULL, RX_BT));
    pd(regexec(&rx, "xx", 0, NULL, 0)); pd(regexec(&rx, "xx", 0, NULL, RX_BT)); en();
    clear(); pd(regexec(&rx, "ab", 4, m, 0)); all();
    clear(); pd(regexec(&rx, "ab", 4, m, RX_BT)); all();
    regfree(&rx);
    rc("\\(a\\)\\1", REG_NOSUB); en();
    clear(); pd(regexec(&rx, "aa", 4, m, 0)); pd(regexec(&rx, "ab", 4, m, 0)); all();
    regfree(&rx);
    rc("(a)(b)", E); en();
    pd(regexec(&rx, "ab", 0, NULL, 0)); pd(regexec(&rx, "ab", 0, NULL, RX_BT)); pd(regexec(&rx, "b", 0, NULL, 0)); en();
    regfree(&rx);
    rc("(a)(b)(c)", E); en();
    clear(); pd(regexec(&rx, "abc", 2, m, 0)); all();
    clear(); pd(regexec(&rx, "abc", 2, m, RX_BT)); all();
    clear(); pd(regexec(&rx, "abc", 1, m, 0)); all();
    regfree(&rx);
    rc("(a)", E); en();
    clear(); pd(regexec(&rx, "a", 4, m, 0)); all();
    clear(); pd(regexec(&rx, "a", 4, m, RX_BT)); all();
    regfree(&rx);
    nsub("\\(a\\)(b)", 0);
    nsub("(a)\\(b\\)", E);
    nsub("((a)|(b))", E);
    nsub("\\(\\(a\\)\\)", 0);
    nsub("", 0);
    nsub("a)", E);
    nsub("(a)*", E);
    return 0;
}
