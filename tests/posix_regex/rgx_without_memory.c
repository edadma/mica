// regcomp and regexec without memory: this program supplies its own malloc, realloc and free, which
// fail the k-th call for k = 1, 2, ... in turn, until a run makes fewer than k calls. Every failing run
// must answer REG_ESPACE (12) and leave nothing allocated; regexec may also answer 0, when a failure
// in the state machine sends the pattern to the backtracker, and then with the right offsets. Each
// pattern's line: runs answering anything else, runs leaving memory allocated, runs with wrong
// offsets, then 1 when some run did answer REG_ESPACE; and the run that made every call's offsets.
#include "test.h"
#include "regex_prelude.h"
static union { unsigned char b[6000]; long l; void *p; } pool;
static size_t top, mark;
static unsigned live, calls, failat;
void *malloc(size_t n) {
    unsigned char *p;
    if (++calls == failat) return NULL;
    n = (n + 7) & ~(size_t)7;
    if (n + 8 > sizeof pool.b - top) return NULL;
    p = pool.b + top;
    memcpy(p, &n, sizeof n);
    top += n + 8;
    live++;
    return p + 8;
}
void free(void *q) { if (q) live--; }
void *realloc(void *q, size_t n) {
    void *p;
    size_t old;
    if (!q) return malloc(n);
    if (!(p = malloc(n))) return NULL;
    memcpy(&old, (unsigned char *)q - 8, sizeof old);
    memcpy(p, q, old < n ? old : n);
    free(q);
    return p;
}
static unsigned bad, leaks, wrong, espace;
static void report(void) { pu(bad); pu(leaks); pu(wrong); pu(espace > 0); en(); bad = leaks = wrong = espace = 0; }
static void comp(const char *pat, int cf) {
    unsigned k;
    int e;
    for (k = 1;; k++) {
        top = mark; live = 0; calls = 0; failat = k;
        e = regcomp(&rx, pat, cf);
        if (!e) { regfree(&rx); if (live) leaks++; break; }
        if (e != REG_ESPACE) bad++; else espace++;
        if (live) leaks++;
    }
    failat = 0;
    report();
}
static void exec(const char *pat, int cf, const char *s, int ef, unsigned n, const regoff_t *want) {
    unsigned k, i, base;
    size_t m2;
    regmatch_t m[5];
    int e;
    top = mark; live = 0; failat = 0;
    pd(regcomp(&rx, pat, cf));
    base = live; m2 = top;
    for (k = 1;; k++) {
        top = m2; calls = 0; failat = k;
        e = regexec(&rx, s, n, m, ef);
        if (live != base) leaks++;
        if (e == REG_ESPACE) espace++;
        else if (e) bad++;
        else for (i = 0; i < n; i++) if (m[i].rm_so != want[2 * i] || m[i].rm_eo != want[2 * i + 1]) { wrong++; break; }
        if (calls < k) break;
    }
    failat = 0;
    regfree(&rx);
    for (i = 0; i < n; i++) { pd(m[i].rm_so); pd(m[i].rm_eo); }
    report();
}
static const regoff_t w1[] = { 1, 5, 1, 5, 1, 4, 1, 3, 1, 2 };
static const regoff_t w2[] = { 0, 20, 18, 19 };
static const regoff_t w3[] = { 0, 4, 2, 4, 2, 3 };
static const regoff_t w4[] = { 0, 2, 1, 2 };
int main(void) {
    ps("regex without memory"); en();
    mark = top;
    comp("((((a)b)*c)d)|x{2}", REG_EXTENDED);
    comp("\\(a\\)*\\1[[:alpha:]]", 0);
    comp("x{2}y*", REG_EXTENDED);
    exec("((((a)b)*c)d)|x{2}", REG_EXTENDED, "zabcd", 0, 5, w1);
    exec("((((a)b)*c)d)|x{2}", REG_EXTENDED, "zabcd", RX_BT, 5, w1);
    exec("\\(a\\)*\\1", 0, "aaaaaaaaaaaaaaaaaaaa", 0, 2, w2);
    // a repetition under the mirror rule (its tables of order, its iterations' copies of the slots)
    exec("((a{1,2}?)b?)*", REG_EXTENDED, "aaab", 0, 3, w3);
    exec("((a{1,2}?)b?)*", REG_EXTENDED, "aaab", RX_BT, 3, w3);
    // the state machine alone (its REG_ESPACE not passed on): its new iterations' numbers and copies of
    // the slots, grown as iterations end, failing in turn
    exec("(a?\?)*", REG_EXTENDED, "aa", RX_VM, 2, w4);
    return 0;
}
