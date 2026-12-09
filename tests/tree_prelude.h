#include <search.h>
static int cmp(const void *a, const void *b) { int x = *(const int *)a, y = *(const int *)b; return x < y ? -1 : x > y; }
static void act(const posix_tnode *n, VISIT w, int d) { pd(**(int *const *)n); putchar("poel"[w]); pd(d); }
static int el(const void *n) { return **(int *const *)n; }
static int v[] = { 50, 30, 70, 20, 40, 60, 80, 35, 75, 65, 40 };

