// An assertion that holds does nothing, and `assert` is a void expression that may stand in a comma
// expression.
#include "test.h"
#include <assert.h>
int main(void) {
    int x = 3;
    int y;
    assert(x == 3);
    assert(1);
    assert(x);
    y = (assert(x > 0), x + 1);
    pd(y);
    ps("ok");
    nl();
    return 0;
}
