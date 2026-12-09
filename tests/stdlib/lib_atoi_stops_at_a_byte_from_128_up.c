// A byte from 128 up is neither white space nor a digit ("C" locale), so it ends the number or
// stands where one should begin.
#include "test.h"
#include "stdlib_prelude.h"
int main(void) {
    pd(atoi("\x85" "5")); pd(atoi("\xA0" "6")); pd(atoi("4\xB9")); pd(atoi("\xFF"));
    nl();
    return 0;
}
