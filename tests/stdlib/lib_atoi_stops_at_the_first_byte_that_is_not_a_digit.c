#include "test.h"
#include "stdlib_prelude.h"
int main(void) {
    pd(atoi("12abc")); pd(atoi("3 4")); pd(atoi("99-1")); pd(atoi("8.5")); pd(atoi("7\n")); pd(atoi("1x0"));
    nl();
    return 0;
}
