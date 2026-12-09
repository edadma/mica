// The direct return answers 0, and `longjmp` makes `setjmp` answer its value: positive, negative,
// the largest `int`, the smallest, and 256, whose low byte is 0.
#include "test.h"
#include <setjmp.h>
static jmp_buf b;
static int i;
static const int vals[] = { 5, -1, 32767, 256, -32767 - 1 };
static void go(void) { longjmp(b, vals[i++]); }
int main(void) {
    switch (setjmp(b)) {
    case 0: ps("0 "); break;
    case 5: ps("5 "); break;
    case -1: ps("-1 "); break;
    case 32767: ps("32767 "); break;
    case 256: ps("256 "); break;
    case -32767 - 1: ps("-32768 "); break;
    default: ps("? "); break;
    }
    if (i < 5) go();
    nl();
    return 0;
}
