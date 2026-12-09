// A failing assertion writes its diagnostic on stderr after what stderr already had and aborts with
// `<file>:<line>: <function>: assertion failed: <expression>` (`docs/libc.md` § Diagnostics);
// stdout's buffered bytes are lost, as `abort` flushes nothing, and the program goes no further.
#include "test.h"
#include <assert.h>
static int check(int x) {
    assert(x < 2);
    return x;
}
int main(void) {
    pd(check(1));
    fputs("before\n", stderr);
    check(5);
    ps("never");
    return 0;
}
