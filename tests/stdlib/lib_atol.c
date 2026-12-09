#include "test.h"
#include "stdlib_prelude.h"
int main(void) {
    printf("%ld %ld %ld %ld %ld %ld %ld %ld %ld %ld\n", atol("0"), atol("70000"), atol("-70000"), atol(" +2147483647"),
        atol("-2147483648"), atol("12abc"), atol(""), atol("x1"), atol(" \t-0"), atol("0065536"));
    return 0;
}
