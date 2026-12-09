// With the heap taken, `setenv` answers -1 with ENOMEM and the environment is as it was: a variable
// already there keeps its value.
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    setenv("K", "old", 1); exhaust();
    errno = 0; pd(setenv("X", "y", 1)); pd(errno == ENOMEM); pt(getenv("X"));
    errno = 0; pd(setenv("K", "new", 1)); pd(errno == ENOMEM); pt(getenv("K")); pd(setenv("K", "new", 0)); nl();
    return 0;
}
