// `__func__` is the enclosing function's name, an array of `const char` whose size counts the NUL
// (C99 §6.4.2.2), which is what the diagnostic names.
#include "test.h"
static void checker(void) { const char *p = __func__; ps(p); pd((int16_t)sizeof __func__); }
int main(void) {
    checker();
    ps(__func__); pd((int16_t)sizeof __func__); pd(__func__[0]);
    nl();
    return 0;
}
