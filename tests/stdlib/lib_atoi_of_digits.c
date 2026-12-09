#include "test.h"
#include "stdlib_prelude.h"
int main(void) {
    pd(atoi("0")); pd(atoi("7")); pd(atoi("123")); pd(atoi("4096")); pd(atoi("32767"));
    nl();
    return 0;
}
