#include "test.h"
#include "stdlib_prelude.h"
int main(void) {
    int first[5], i, same = 1;
    srand(1234);
    for (i = 0; i < 5; i++) first[i] = rand();
    srand(1234);
    for (i = 0; i < 5; i++) same = same && rand() == first[i];
    pd(same);
    nl();
    return 0;
}
