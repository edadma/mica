// `exit(5)` calls the functions before it flushes the streams, so what they print appears after what
// `main` left in stdout's buffer; a function registered while they run is called next; the status is
// `exit`'s (C99 §7.20.4.3p2-p5).
#include "test.h"
static void z(void) { printf("z\n"); }
static void b(void) { printf("b "); }
static void a(void) { printf("a "); atexit(b); }
int main(void) {
    atexit(z);
    atexit(a);
    printf("main ");
    exit(5);
    ps("never");
    return 0;
}
