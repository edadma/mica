// Several buffers at once: a jump to an outer one from inside a function that armed an inner one,
// and three buffers of an array armed in turn, each jumped to.
#include "test.h"
#include <setjmp.h>
static jmp_buf outer, inner;
static jmp_buf bs[3];
static int k;
static void leaf(int which) { if (which) longjmp(outer, 2); longjmp(inner, 1); }
static void middle(void) {
    if (setjmp(inner) == 0) { ps("m0 "); leaf(0); }
    ps("m1 ");
    leaf(1);
    ps("never ");
}
static void hop(void) { longjmp(bs[k], k + 10); }
int main(void) {
    switch (setjmp(outer)) {
    case 0: ps("o0 "); middle(); ps("never "); break;
    case 2: ps("o2 "); break;
    }
    for (k = 0; k < 3; k++) {
        switch (setjmp(bs[k])) {
        case 0: hop(); break;
        case 10: ps("a "); break;
        case 11: ps("b "); break;
        case 12: ps("c "); break;
        }
    }
    nl();
    return 0;
}
