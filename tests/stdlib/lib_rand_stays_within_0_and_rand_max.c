// Every value is from 0 to RAND_MAX, and over a few thousand draws both ends of the range appear.
#include "test.h"
#include "stdlib_prelude.h"
int main(void) {
    int i, bad = 0, low = 0, high = 0;
    for (i = 0; i < 4000; i++) {
        int r = rand();
        if (r < 0 || r > 32767) bad++;
        if (r < 1024) low = 1;
        if (r > 32767 - 1024) high = 1;
    }
    pd(bad); pd(low); pd(high);
    nl();
    return 0;
}
