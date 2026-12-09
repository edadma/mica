#include "test.h"
#include "stdlib_prelude.h"
static void show(long n, long d) { ldiv_t r = ldiv(n, d); printf("%ld %ld|", r.quot, r.rem); }
int main(void) {
    show(7L, 2L); show(-7L, 2L); show(7L, -2L); show(-7L, -2L); show(100000L, 7L); show(-100000L, 7L);
    show((long)INT32_MIN, 1L); show((long)INT32_MAX, 65536L); show(0L, 3L);
    printf("\n");
    return 0;
}
