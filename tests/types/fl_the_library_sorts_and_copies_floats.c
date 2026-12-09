// `qsort` with a `double` comparator, and `float` data copied by `memcpy`.
#include "test.h"
#include "wide_prelude.h"
static int cmp(const void *a, const void *b) { double x = *(const double *)a, y = *(const double *)b; return (x > y) - (x < y); }
int main(void) {
    double v[7] = { 3.5, -0.25, 1e10, -1e-5, 0, 2.75, -7 }; float f[3] = { 1.5f, -2, 0.1f }, g[3]; int i;
    qsort(v, 7, sizeof v[0], cmp); memcpy(g, f, sizeof f);
    for (i = 0; i < 7; i++) pdb(v[i]); for (i = 0; i < 3; i++) pf(g[i]); nl();
    return 0;
}
