#include <regex.h>
/* posix_regex/'s helpers. RX_BT is the eflags bit src/regex/__regex.h keeps for tests, making regexec
   use its backtracker; RX_VM makes it use its state machine alone. */
#define RX_VM 0x100
#define RX_BT 0x200
static regex_t rx;
/* A line's end, after the space the last number left. */
static void en(void) { putchar(';'); nl(); }
/* regcomp's answer for pat, then re_nsub when it compiled; nonzero when it did not. */
static int rc(const char *pat, int cf) { int e = regcomp(&rx, pat, cf); pd(e); if (!e) pu((uint16_t)rx.re_nsub); return e; }
/* regexec's answer for s with eflags ef, then each of the n offsets' pairs when it matched. */
static void rm(const char *s, unsigned n, int ef) {
    regmatch_t m[10]; unsigned i; int e;
    for (i = 0; i < 10; i++) m[i].rm_so = m[i].rm_eo = -7;
    e = regexec(&rx, s, n, m, ef); pd(e);
    if (!e) for (i = 0; i < n; i++) { pd(m[i].rm_so); pd(m[i].rm_eo); }
}
/* One line: pat compiled with cf, then s matched with eflags ef by the state machine (regexec's own
   choice) and, after "|", by the backtracker; every subexpression's offsets. */
static void t(const char *pat, int cf, const char *s, int ef) {
    if (!rc(pat, cf)) { unsigned n = rx.re_nsub < 9 ? (unsigned)rx.re_nsub + 1 : 10; rm(s, n, ef); ps("| "); rm(s, n, ef | RX_BT); regfree(&rx); }
    en();
}
/* The same with one matcher: for a pattern holding a back-reference, which only the backtracker runs. */
static void t1(const char *pat, int cf, const char *s, int ef) {
    if (!rc(pat, cf)) { unsigned n = rx.re_nsub < 9 ? (unsigned)rx.re_nsub + 1 : 10; rm(s, n, ef); regfree(&rx); }
    en();
}
