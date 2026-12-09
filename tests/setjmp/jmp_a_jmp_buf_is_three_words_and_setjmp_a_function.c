// A `jmp_buf` is three `int`s, SP, Y and the return address — six bytes, twelve with a 32-bit `int`
// (`docs/libc.md` § Non-local jumps) — and `setjmp` is a function rather than a macro, so it may be
// called through a pointer and the jump still lands after that call.
#include "test.h"
#include <setjmp.h>
static jmp_buf b;
int main(void) {
    int (*f)(jmp_buf) = setjmp;
    pd(sizeof(jmp_buf));
#ifdef setjmp
    ps("macro ");
#endif
    switch (f(b)) {
    case 0: ps("0 "); longjmp(b, 3); break;
    case 3: ps("3 "); break;
    }
    nl();
    return 0;
}
