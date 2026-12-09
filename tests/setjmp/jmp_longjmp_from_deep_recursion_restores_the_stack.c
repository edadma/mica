// A jump from two hundred calls down lands in `main`'s frame with SP where it was: a function called
// afterwards gets its local at the same address as before, deep recursion and the allocator still
// work, and a hundred more jumps from fifty calls down leave SP where it was too.
#include "test.h"
#include <setjmp.h>
static jmp_buf b;
static int rounds;
static char *seen;
static void probe(void) { char c; seen = &c; }
static int down(int n, int v) { char pad[8]; pad[0] = (char)n; if (n == 0) longjmp(b, v); return down(n - 1, v) + pad[0]; }
static int sum(int n) { return n == 0 ? 0 : n + sum(n - 1); }
int main(void) {
    char *before;
    char *m;
    probe(); before = seen;
    if (setjmp(b) == 0) down(200, 9);
    probe(); pd(seen == before);
    if (setjmp(b) < 100) { rounds++; down(50, rounds); }
    probe(); pd(seen == before); pd(rounds);
    pd(sum(200));
    m = malloc(100); strcpy(m, "heap"); ps(m); free(m);
    nl();
    return 0;
}
