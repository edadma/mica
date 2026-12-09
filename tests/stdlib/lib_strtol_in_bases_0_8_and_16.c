#include "test.h"
#include "stdlib_prelude.h"
#include "strto_prelude.h"
int main(void) {
    sl("0x1F", 16); sl("0X1f", 0); sl("1f", 16); sl("+0x10", 0); sl("-0x80000000", 16); sl("017", 0); sl("017", 10);
    sl("019", 0); sl("777", 8); sl("10", 0); sl("0", 0); printf("\n");
    return 0;
}
