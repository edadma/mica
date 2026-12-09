// `%p` reads what `%p` prints, hexadecimal with an optional `0x`, into a pointer.
#include "test.h"
#include "scan_prelude.h"
int main(void) {
    void *p = 0, *q = 0;
    char b[8];
    sprintf(b, "%p", (void *)b);
    pd(sscanf(b, "%p", &p)); pd(p == (void *)b); pd(sscanf("a0", "%p", &q)); pd(q == (void *)0xa0); nl();
    return 0;
}
