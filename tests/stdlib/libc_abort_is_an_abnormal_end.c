// `abort` ends the program abnormally from anywhere, nothing after it running; it does not flush, so
// what was put on the fully buffered stdout is lost (C99 §7.20.4.1 leaves that to the library).
#include "test.h"
static void deep(int n) { if (n == 0) abort(); deep(n - 1); }
int main(void) {
    ps("before");
    deep(4);
    ps("after");
    exit(1);
}
