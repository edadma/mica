// One buffer armed again on each pass of a loop, and a `while` whose controlling expression is the
// `setjmp` call, re-armed by every jump back to it.
#include "test.h"
#include <setjmp.h>
static jmp_buf b;
static int n;
static void again(void) { longjmp(b, ++n); }
int main(void) {
    int i;
    for (i = 0; i < 4; i++) {
        if (setjmp(b) == 0) { pd(i); again(); }
        else ps("back ");
    }
    nl();
    n = 0;
    while (setjmp(b) < 3) again();
    pd(n);
    nl();
    return 0;
}
