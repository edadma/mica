// EXAMPLE 1 and EXAMPLE 2 of C99 §7.19.6.2p19–p20: a field width splits `56789` between `%2d` and `%f`,
// and the `a` after the scan set's digits is the next character read.
#include "test.h"
#include "scan_prelude.h"
int main(void) {
    int n, i;
    float x;
    char name[50];
    n = fscanf(stdin, "%d%f%s", &i, &x, name);
    pd(n); pd(i); printf("%g ", x); ps(name); nl();
    n = fscanf(stdin, "%2d%f%*d %[0123456789]", &i, &x, name);
    pd(n); pd(i); printf("%g ", x); ps(name); pd(getchar()); nl();
    return 0;
}
