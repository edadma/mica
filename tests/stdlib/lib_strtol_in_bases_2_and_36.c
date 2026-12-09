#include "test.h"
#include "stdlib_prelude.h"
#include "strto_prelude.h"
int main(void) {
    sl("1011", 2); sl("12", 2); sl("z", 36); sl("Zz", 36); sl("-zz", 36); sl("1z", 35); printf("\n");
    return 0;
}
