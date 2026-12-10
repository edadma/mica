// POSIX.1-2024 XBD 9.1: of the matches starting earliest, the longest; then each subexpression from
// left to right the longest the whole match allows. A matcher taking the first alternative that works
// gives other answers for every line here. Each line: regcomp's answer and re_nsub, then regexec's
// answer and the offsets on the state machine and, after "|", on the backtracker (regex_prelude.h).
#include "test.h"
#include "regex_prelude.h"
int main(void) {
    t("(a|ab)(c|bcd)(d*)", REG_EXTENDED, "abcd", 0);
    t("(a|ab)(bc|c)", REG_EXTENDED, "abc", 0);
    t("xy|xyz", REG_EXTENDED, "xyz", 0);
    t("a|ab|abc", REG_EXTENDED, "abcd", 0);
    t("b+|a", REG_EXTENDED, "abbb", 0);
    t("(a|ab)(c|bcd)", REG_EXTENDED, "abcd", 0);
    t("(wee|week)(knights|night)", REG_EXTENDED, "weeknights", 0);
    t("(a*)(b|abc)", REG_EXTENDED, "abc", 0);
    t("((a|ab)(c|bcd)?)(d*)", REG_EXTENDED, "abcd", 0);
    // the whole match's length before any subexpression's
    t("(a|ab)(bcd)?", REG_EXTENDED, "abcd", 0);
    t("(ab|a)(bc)?", REG_EXTENDED, "abc", 0);
    t("(a*)(ab)?b?", REG_EXTENDED, "aabb", 0);
    t("(a|ab)(c|bcd)?(d*)", REG_EXTENDED, "abcd", 0);
    // the same in a BRE
    t("\\(a\\|ab\\)\\(c\\|bcd\\)\\(d*\\)", 0, "abcd", 0);
    t("\\(a\\|ab\\)\\(bcd\\)\\?", 0, "abcd", 0);
    t("\\(ab\\|a\\)\\(bc\\)\\?", 0, "abc", 0);
    t("\\(a*\\)\\(ab\\)\\?b\\?", 0, "aabb", 0);
    t("\\(a\\|ab\\)\\(c\\|bcd\\)\\?\\(d*\\)", 0, "abcd", 0);
    t("\\(a\\|ab\\)\\(bcd\\)\\{0,1\\}", 0, "abcd", 0);
    return 0;
}
