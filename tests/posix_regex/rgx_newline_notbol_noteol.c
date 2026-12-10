// REG_NEWLINE's four effects (POSIX.1-2024 regcomp): '.' and a non-matching list do not match '\n',
// '^' matches after one and '$' before one; a '\n' in the pattern or a matching list still matches.
// REG_NOTBOL: the string's start is not a line's start; REG_NOTEOL: its end is not a line's end; each
// alone and both, with and without REG_NEWLINE.
#include "test.h"
#include "regex_prelude.h"
#define N REG_NEWLINE
#define NB REG_NOTBOL
#define NE REG_NOTEOL
int main(void) {
    t("^b", 0, "a\nb", 0);
    t("^b", N, "a\nb", 0);
    t("a$", 0, "a\nb", 0);
    t("a$", N, "a\nb", 0);
    t("a$", N, "ab\na", 0);
    t("a.b", 0, "a\nb", 0);
    t("a.b", N, "a\nb", 0);
    t("a[^x]b", 0, "a\nb", 0);
    t("a[^x]b", N, "a\nb", 0);
    t("[^a]", 0, "\n", 0);
    t("[^a]", N, "\n", 0);
    t("[\n]", N, "\n", 0);
    t("a\nb", N, "a\nb", 0);
    t("^a", 0, "a\nb", NB);
    t("^a", N, "a\nb", NB);
    t("^b", N, "a\nb", NB);
    t("b$", 0, "a\nb", NE);
    t("b$", N, "a\nb", NE);
    t("a$", N, "a\nb", NE);
    t("^", 0, "", NB);
    t("$", 0, "", NE);
    t("^$", 0, "", NB | NE);
    t("^$", N, "\n", NB | NE);
    t("^$", N, "\n\n", NB | NE);
    t("^b$", N, "a\nb\nc", NB | NE);
    t("^a$", 0, "a", NB | NE);
    return 0;
}
