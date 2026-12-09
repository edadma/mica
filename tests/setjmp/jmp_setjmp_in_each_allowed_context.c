// Every context C99 §7.13.1.1p4 allows for the call — the whole controlling expression of an `if` or
// a `switch`, `!` of it, a comparison with a constant, and an expression statement, cast to void or
// not — and `x = setjmp(…)`, an assignment many programs write; each comes back once.
#include "test.h"
#include <setjmp.h>
static jmp_buf b;
static int n;
static int passes;
static void again(void) { longjmp(b, ++n); }
int main(void) {
    int x;
    n = 0; if (setjmp(b)) ps("if-back "); else { ps("if "); again(); }
    n = 0;
    switch (setjmp(b)) { case 0: ps("sw "); again(); case 1: ps("sw-back "); break; }
    n = 0; if (!setjmp(b)) { ps("not "); again(); } else ps("not-back ");
    n = 0; if (setjmp(b) != 0) ps("ne-back "); else { ps("ne "); again(); }
    nl();
    n = 0; passes = 0;
    setjmp(b);
    if (++passes == 1) again();
    pd(passes);
    n = 0; passes = 0;
    (void)setjmp(b);
    if (++passes == 1) again();
    pd(passes);
    n = 0;
    x = setjmp(b);
    pd(x);
    if (x == 0) again();
    nl();
    return 0;
}
