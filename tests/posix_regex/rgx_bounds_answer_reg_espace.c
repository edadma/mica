// regcomp's and regexec's bounds (src/regex/__regex.h): a program of at most 8192 bytes, past it
// REG_ESPACE (12) from regcomp; four "(a){255}" (2046 bytes each) and the end (1) leave 7 bytes, which
// "bbb." fills exactly (three 2-byte characters and a 1-byte '.') and "bbbb" passes by one; with a
// 32-bit int the heap the library's code leaves cannot hold the full program and regcomp's working
// memory beside it, on any build, so there "bbb." too answers REG_ESPACE, from running out. The state
// machine's tables hold at most 8192 slot values: past them regexec hands the pattern to the
// backtracker, whose stack holds 1024 entries ("(a)*" takes 3 an iteration and 2 more: 200 a's fit
// easily, 340 a's fit exactly and 341 do not; the 340 a's are tried with a 16-bit int alone, as a
// 32-bit one leaves the heap little room past the full stack) and which takes at most 1,000,000 steps. Each line: regcomp's answer and re_nsub, then
// regexec's on the default, the backtracker and (after "/") the state machine alone, 0x100.
// XBD 9.2: any pattern of 256 bytes compiles: 100 subexpressions nested, and 64 brackets.
#include "test.h"
#include "regex_prelude.h"
#include <limits.h>
#define E REG_EXTENDED
static char p[300], s[420];
static void three(const char *pat, int cf, const char *str) {
    if (!rc(pat, cf)) { rm(str, 2, 0); ps("| "); rm(str, 2, RX_BT); ps("/ "); rm(str, 2, RX_VM); regfree(&rx); }
    en();
}
int main(void) {
    int i;
    strcpy(p, "(a){255}(a){255}(a){255}(a){255}bbb.");
    three(p, E, "x");
    strcpy(p, "(a){255}(a){255}(a){255}(a){255}bbbb");
    three(p, E, "x");
    memset(s, 'a', 255);
    three("(a){255}", E, s);
    s[200] = '\0';
    three("(a)*", E, s);
    memset(s, 'a', 340);
#if INT_MAX == 32767
    three("(a)*", E, s);
#endif
    s[340] = 'a';
    three("(a)*", E, s);
    // the stack filling as an iteration's start clears the subexpressions within it, and as a
    // repeated byte's run is kept to give back
    memset(s, 'a', 30);
    s[30] = '\0';
    three("(()()()()()()()()()()a)*", E, s);
    for (i = 0; i < 200; i++) memcpy(s + 2 * i, "ba", 2);
    s[400] = '\0';
    three("()()(b*a)*", E, s);
    // the program's bound reached while a subexpression is copied: 38 bytes a copy, 41 an optional
    // one, 255 of them
    three("(abcdefghijklmnop){255}", E, "x");
    three("(abcdefghijklmnop){0,255}", E, "x");
    // the state machine's tables of order under the mirror rule: 189 states, 2 places each (the
    // iteration empty so far or not), 379 numbers, 379 x 379 bytes past half of 262144
    three("(a{0,180}?){1}", E, "aa");
    // the slot values' bound passed by the states counted repetitions stand for, not by their
    // instructions: nine "a{0,255}" are ten instructions with the end, but 9 x 256 + 1 states
    three("a{0,255}a{0,255}a{0,255}a{0,255}a{0,255}a{0,255}a{0,255}a{0,255}a{0,255}", E, "x");
    for (i = 0; i < 100; i++) { p[i] = '('; p[101 + i] = ')'; }
    p[100] = 'a';
    p[201] = '\0';
    t(p, E, "a", 0);
    for (i = 0; i < 64; i++) memcpy(p + 4 * i, "[ab]", 4);
    p[256] = '\0';
    memset(s, 'b', 64);
    s[64] = '\0';
    t(p, E, s, 0);
    return 0;
}
