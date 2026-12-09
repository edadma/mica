// Under `NDEBUG` the argument is not evaluated, side effects and all.
#include "test.h"
#define NDEBUG
#include <assert.h>
int main(void) {
    int i = 0;
    assert(i++ == 5);
    assert(++i);
    assert(putchar('!'));
    pd(i);
    nl();
    return 0;
}
