#include "test.h"
#include "stdlib_prelude.h"
#include "strto_prelude.h"
int main(void) {
    sl("123", 10); sl("-123", 10); sl("  +77xyz", 10); sl("2147483647", 10); sl("-2147483648", 10); sl("-0", 10);
    printf("%ld\n", strtol("42", NULL, 10));
    return 0;
}
