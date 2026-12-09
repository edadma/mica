#include "test.h"
#include "stdlib_prelude.h"
int main(void) {
    pd(atoi(" 12")); pd(atoi("\t\n\v\f\r 34")); pd(atoi("   -56")); pd(atoi("\n+7"));
    nl();
    return 0;
}
