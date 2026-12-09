// `exit`, here by returning from `main`, calls the registered functions the last registered first, a
// function registered twice twice (C99 §7.20.4.2, §7.20.4.3).
#include "test.h"
static void a(void) { ps("a"); }
static void b(void) { ps("b"); }
static void c(void) { ps("c"); }
int main(void) {
    pd(atexit(a)); pd(atexit(b)); pd(atexit(c)); pd(atexit(a));
    ps("main ");
    return 0;
}
