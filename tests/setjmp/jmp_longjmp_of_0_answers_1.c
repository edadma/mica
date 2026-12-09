// `longjmp(env, 0)` makes `setjmp` answer 1 (C99 §7.13.2.1p4).
#include "test.h"
#include <setjmp.h>
static jmp_buf b;
static int jumped;
int main(void) {
    switch (setjmp(b)) {
    case 0: ps("0 "); if (!jumped) { jumped = 1; longjmp(b, 0); } break;
    case 1: ps("1 "); break;
    default: ps("? "); break;
    }
    nl();
    return 0;
}
