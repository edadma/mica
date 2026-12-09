#include "test.h"
#include "stdlib_prelude.h"
int main(void) {
    pd(atoi("-1")); pd(atoi("+42")); pd(atoi("-0")); pd(atoi("+0")); pd(atoi("-32767")); pd(atoi("-32768"));
    nl();
    return 0;
}
