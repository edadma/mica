// `ffs`, `ffsl` and `ffsll` answer the place of the least significant bit set, counting from 1, or 0
// for 0; the most negative value of each type has only its top bit (POSIX.1-2024 ffs).
#include "test.h"
#include "posix_prelude.h"
#include <strings.h>
#include <limits.h>
int main(void) {
    pd(ffs(0)); pd(ffs(1)); pd(ffs(2)); pd(ffs(12)); pd(ffs(-1)); pd(ffs(0x100)); pd(ffs(INT_MIN)); nl();
    pd(ffsl(0)); pd(ffsl(0x10000L)); pd(ffsl(-2L)); pd(ffsl(LONG_MIN)); nl();
    pd(ffsll(0)); pd(ffsll(6)); pd(ffsll(1LL << 40)); pd(ffsll(LLONG_MIN)); nl();
    return 0;
}
