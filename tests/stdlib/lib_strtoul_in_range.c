#include "test.h"
#include "stdlib_prelude.h"
#include "strto_prelude.h"
int main(void) {
    su("4294967295", 10); su("0xFFFFFFFF", 0); su("  123abc", 0); su("0777", 0); su("1z", 36); su("+65536", 10);
    printf("%lu\n", strtoul("7", NULL, 0));
    return 0;
}
