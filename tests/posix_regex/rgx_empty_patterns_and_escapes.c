// Empty patterns, empty alternatives and empty matches, which yalibc allows in both grammars (POSIX
// leaves an empty ERE branch undefined): each matches the null string where nothing longer does, the
// leftmost such place winning over a longer match further on. Then escapes: a backslash before a
// special character makes it ordinary in both grammars, before an ordinary one it is that character;
// a trailing backslash is REG_EESCAPE (5). In a BRE "\+", "\?" and "\|" are the ERE operators (POSIX.1-2024
// lets an implementation choose); in an ERE they are the characters, as '(' and '{' are in a BRE.
// An ERE's ')' with no '(' is the character (XBD 9.4.3); a BRE's "\)" with no "\(" is REG_EPAREN (8).
#include "test.h"
#include "regex_prelude.h"
#define E REG_EXTENDED
int main(void) {
    t("", E, "abc", 0);
    t("", 0, "", 0);
    t("(|a)", E, "a", 0);
    t("a|", E, "b", 0);
    t("a|", E, "a", 0);
    t("|", E, "x", 0);
    t("()", E, "x", 0);
    t("\\(\\)", 0, "x", 0);
    t("x*", E, "", 0);
    t("x*", E, "ab", 0);
    t("a*", E, "baaa", 0);
    t("x*$", E, "ab", 0);
    t("a\\|", 0, "b", 0);
    // escapes
    t("a\\", E, "a", 0);
    t("a\\", 0, "a", 0);
    t("\\", 0, "a", 0);
    t("\\.", E, "a.", 0);
    t("\\.", 0, "a.", 0);
    t("\\*", E, "a*", 0);
    t("\\*", 0, "a*", 0);
    t("\\[", E, "[", 0);
    t("\\[", 0, "[", 0);
    t("\\q", E, "q", 0);
    t("\\q", 0, "q", 0);
    t("\\\\", E, "\\", 0);
    t("a\\+", 0, "aaa", 0);
    t("a\\?b", 0, "b", 0);
    t("a\\|b", 0, "b", 0);
    t("a\\+", E, "a+", 0);
    t("a\\?", E, "a?", 0);
    t("a\\|b", E, "a|b", 0);
    t("\\(", E, "(", 0);
    t("(", 0, "(", 0);
    t("\\{", E, "{", 0);
    t("{", 0, "{", 0);
    t(")", E, ")", 0);
    t("a)", E, "a)", 0);
    t("\\)", 0, ")", 0);
    t("(a", E, "a", 0);
    t("((a)", E, "a", 0);
    t("\\(a", 0, "a", 0);
    t("a+", 0, "a+", 0);
    return 0;
}
