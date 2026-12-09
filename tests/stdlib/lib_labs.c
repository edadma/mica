#include "test.h"
#include "stdlib_prelude.h"
int main(void) {
    printf("%ld %ld %ld %ld %ld %ld %ld\n", labs(0L), labs(5L), labs(-5L), labs(70000L), labs(-70000L), labs(-2147483647L), labs(65536L));
    return 0;
}
