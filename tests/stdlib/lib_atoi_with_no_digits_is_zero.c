#include "test.h"
#include "stdlib_prelude.h"
int main(void) {
    pd(atoi("")); pd(atoi("abc")); pd(atoi("-")); pd(atoi("+")); pd(atoi("   ")); pd(atoi("- 5")); pd(atoi("+-3")); pd(atoi("--3"));
    nl();
    return 0;
}
