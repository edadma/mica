// Back-references, POSIX.1-2024 XBD 9.3.6: "\n" matches what subexpression n matched. One to a
// subexpression that took no part (or none in the iteration in force) does not match. One to a
// subexpression not yet closed, or past the number there are, is REG_ESUBREG (6). Under REG_ICASE the
// text matched again compares without case. The backtracker alone runs these (a state machine cannot
// follow one), so each line has one answer; it gives up with REG_ESPACE (12) past its bound of steps.
// An ERE takes "\1" too, which POSIX leaves undefined.
#include "test.h"
#include "regex_prelude.h"
int main(void) {
    t1("\\(a\\)\\1", 0, "aa", 0);
    t1("\\(a*\\)\\1", 0, "aaaa", 0);
    t1("\\(a*\\)\\1", 0, "aaa", 0);
    t1("\\(a*\\)b\\1", 0, "b", 0);
    t1("\\(a\\)*\\1", 0, "a", 0);
    t1("\\(a\\)*\\1", 0, "aa", 0);
    t1("\\(a\\)\\|b\\1", 0, "b", 0);
    t1("\\(a\\(b\\)*\\)*\\2", 0, "abab", 0);
    t1("\\(a\\(b\\)*\\)*\\2", 0, "abb", 0);
    t1("^\\(ab*\\)*\\1$", 0, "ababbabb", 0);
    t1("^\\(ab*\\)*\\1$", 0, "ababbab", 0);
    t1("\\(.\\)\\(.\\)\\2\\1", 0, "xabbay", 0);
    t1("\\(a\\)\\1", REG_ICASE, "aA", 0);
    t1("\\(A\\)\\1", REG_ICASE, "aA", 0);
    t1("\\([a-c]*\\)x\\1", REG_ICASE, "AbCxaBc", 0);
    t1("\\(a\\)\\1", 0, "aA", 0);
    t1("(a)\\1", REG_EXTENDED, "aa", 0);
    t1("(a|b)*\\1", REG_EXTENDED, "abb", 0);
    t1("\\(a*\\)*\\1b", 0, "aaaaaaaaaaaaaaaaaaaaaaaa", 0);
    t1("\\(a\\1\\)", 0, "aa", 0);
    t1("\\(a\\)\\2", 0, "aa", 0);
    t1("a\\1", 0, "a", 0);
    t1("\\(\\(a\\)\\2\\)", 0, "aa", 0);
    t1("(a)\\2", REG_EXTENDED, "aa", 0);
    return 0;
}
