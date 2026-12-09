// With a binary32 `double` (`-mdouble=32`) `%lf` and `%Lf` store four bytes, a float's.
#include "test.h"
#include "scan_prelude.h"
int main(void) {
    double d = 0;
    long double ld = 0;
    pd(sizeof d); sscanf("0.1", "%lf", &d); pm(&d, sizeof d); sscanf("-2.5", "%Lf", &ld); pm(&ld, sizeof ld);
    sscanf("-inf", "%lf", &d); pm(&d, sizeof d); errno = 0; sscanf("1e300", "%lf", &d); pm(&d, sizeof d); pd(errno);
    return 0;
}
