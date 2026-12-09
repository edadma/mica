// At the end of the input `getchar` answers EOF, and again on every call after.
#include "test.h"
int main(void) {
    pd(getchar()); pd(getchar()); pd(getchar());
    nl();
    return 0;
}
