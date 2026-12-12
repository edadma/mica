// Over the portable library (`tests/README.md` § Library builds) — the core's own C for every member a port
// may supply in its own way — scanf reads an integer, a hexadecimal float and a decimal double as it
// does over the port's.
#include "test.h"
#include "scan_prelude.h"
int main(void) {
    float f = 0;
    double d = 0;
    int a = 0;
    pd(sscanf("-12 0x1.8p1 2.5e-3 x", "%d%f%lf", &a, &f, &d)); pd(a); fbits(f); dbits(d); nl();
    return 0;
}
