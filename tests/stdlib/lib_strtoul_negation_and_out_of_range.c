// `strtoul` negates a minus sign's value as an `unsigned long`, and past `ULONG_MAX` answers it and
// `ERANGE`, held to C99 at 32 bits.
#include "test.h"
#include "strto_prelude.h"
int main(void) {
    su("-1", 10); su("-4294967295", 10); su("-4294967296", 10); su("4294967296", 10); su("0x1FFFFFFFF", 16);
    su("-0", 0); su("99999999999", 0); printf("\n");
    return 0;
}
