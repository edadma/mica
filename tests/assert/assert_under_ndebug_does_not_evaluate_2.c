// Without `NDEBUG` the argument is evaluated exactly once.
#include "test.h"
#include <assert.h>
int main(void) {
    int i = 0;
    assert(i++ == 0);
    assert(++i);
    pd(i);
    nl();
    return 0;
}
