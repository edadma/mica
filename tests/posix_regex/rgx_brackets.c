// Bracket expressions, POSIX.1-2024 XBD 9.3.5, in the C locale: ']' first is the character, '-' first
// or last is, a range's ends are bytes or one-byte collating symbols ("[.-.]"), "[=a=]" is the one
// byte a, the classes are the twelve of wctype. A collating symbol of more than one byte is
// REG_ECOLLATE (3) ("[.space.]" among them: the C locale has no multi-character collating element); an
// unknown class REG_ECTYPE (4); an unclosed bracket, class, symbol or equivalence class REG_EBRACK (7);
// a range out of order, or with a class at either end, REG_ERANGE (11). Bytes 0x80 to 0xFF are bytes
// like any other. Under REG_ICASE a range matches either case.
#include "test.h"
#include "regex_prelude.h"
#define E REG_EXTENDED
#define I (REG_EXTENDED | REG_ICASE)
int main(void) {
    t("[]]", E, "]", 0);
    t("[]a]", E, "a", 0);
    t("[^]]", E, "]", 0);
    t("[^]]", E, "x", 0);
    t("[^]a]", E, "ab", 0);
    t("[a-]", E, "-", 0);
    t("[-a]", E, "-", 0);
    t("[!--]", E, ",", 0);
    t("[!--]", E, "-", 0);
    t("[!--]", E, ".", 0);
    t("[[.-.]]", E, "-", 0);
    t("[[.-.]-0]", E, "/", 0);
    t("[[=a=]]", E, "a", 0);
    t("[[=a=]]", E, "b", 0);
    t("[a-a]", E, "a", 0);
    t("[[:digit:][:upper:]]", E, "aQ", 0);
    t("[[:alpha:]-]", E, "-", 0);
    t("[[:alpha:]]+", E, "ab1", 0);
    t("[\x80-\xff]", E, "a\xc3", 0);
    t("[^\x80-\xff]", E, "\xc3" "a", 0);
    t(".", E, "\xff", 0);
    t("\xe9", E, "x\xe9", 0);
    t("[a-c]", I, "B", 0);
    t("[A-C]", I, "b", 0);
    t("[^a-c]", I, "B", 0);
    t("[^a-c]", I, "Bd", 0);
    t("[[:upper:]]", I, "a", 0);
    t("x", I, "X", 0);
    t("X", I, "x", 0);
    t("[[.space.]]", E, " ", 0);
    t("[[.ab.]]", E, "a", 0);
    t("[[=ab=]]", E, "a", 0);
    t("[[:foo:]]", E, "a", 0);
    t("[[:alphabet:]]", E, "a", 0);
    t("[[:alpha:", E, "a", 0);
    t("[[.a", E, "a", 0);
    t("[[=a", E, "a", 0);
    t("[a", E, "a", 0);
    t("[", E, "a", 0);
    t("[^", E, "a", 0);
    t("[]", E, "a", 0);
    t("[z-a]", E, "a", 0);
    t("[b-a]", E, "a", 0);
    t("[[:alpha:]-z]", E, "a", 0);
    t("[a-[:alpha:]]", E, "a", 0);
    t("[]-a]", E, "a", 0);
    t("[[a]", E, "[", 0);
    t("[!-[]", E, "[", 0);
    t("[[:alpha:]-", E, "a", 0);
    t("[a-", E, "a", 0);
    t("[a-[.xy.]]", E, "a", 0);
    t("[]a]", 0, "]", 0);
    t("[^]a]", 0, "b", 0);
    return 0;
}
