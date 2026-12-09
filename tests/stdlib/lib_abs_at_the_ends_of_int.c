#include "test.h"
#include "stdlib_prelude.h"
int main(void) {
    pd(abs(32767)); pd(abs(-32767)); pd(abs(256)); pd(abs(-256)); pd(abs(-255));
    nl();
    return 0;
}
