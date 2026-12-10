// quick_exit (C11 §7.22.4.3, §7.22.4.7): at_quick_exit takes 32 registrations and refuses a 33rd with
// a nonzero answer; quick_exit calls them the last first, a function one of them registers next (after
// those already called, p3), calls none of atexit's, flushes no stream — what waits in stdout's buffer
// and in a file's is lost, the file left empty — and ends the program with its status, as _Exit does.
// The functions write on stderr, which has no buffer.
#include "test.h"
static int calls;
static void first(void) { fprintf(stderr, "first %d\n", calls); }
static void count(void) { calls++; }
static void late(void) { fputs("late\n", stderr); }
static void last(void) { fprintf(stderr, "last %d %d\n", calls, at_quick_exit(late)); }
static void never(void) { fputs("atexit\n", stderr); }
int main(void) {
    FILE *f = fopen("u", "w");
    int i, r = 0;
    pd(atexit(never));
    pd(at_quick_exit(first));
    for (i = 0; i < 30; i++) r |= at_quick_exit(count);
    pd(r); pd(at_quick_exit(last)); pd(at_quick_exit(count) != 0); putchar('.'); nl();
    fflush(stdout);
    ps("lost\n");
    fputs("unflushed", f);
    quick_exit(3);
}
