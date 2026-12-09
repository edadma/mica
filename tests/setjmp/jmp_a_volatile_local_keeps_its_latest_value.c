// A `volatile` automatic holds the value it was last given before the jump (C99 §7.13.2.1p3): an
// `int` written twice, a `long`, a `char`, an array element and a value changed in a loop.
#include "test.h"
#include <setjmp.h>
static jmp_buf b;
static void jump(void) { longjmp(b, 1); }
int main(void) {
    volatile int v = 1;
    volatile long l = 1;
    volatile char c = 'a';
    volatile int arr[2];
    volatile int count = 0;
    int i;
    arr[0] = 0; arr[1] = 0;
    if (setjmp(b)) {
        pd(v); pd((int16_t)(l / 1000)); putchar(c); putchar(' '); pd(arr[1]); pd(count);
        nl();
        return 0;
    }
    v = 7; v = 42; l = 100000L; c = 'z'; arr[1] = -3;
    for (i = 0; i < 5; i++) count += i;
    jump();
    return 1;
}
