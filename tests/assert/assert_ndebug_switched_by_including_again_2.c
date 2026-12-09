// An assertion made nothing by `NDEBUG` stays nothing after an inclusion without it, while one written
// after that inclusion checks again, and, failing, aborts.
#include "test.h"
#define NDEBUG
#include <assert.h>
static void off(void) { assert(0); }
#undef NDEBUG
#include <assert.h>
int main(void) {
    int n = 0;
    off();
    assert(n == 1);
    return 0;
}
