// A `%` sequence outside the set is written as it stands and takes no argument: `l` before `p` or
// `%`, `ll` before `p` and `j` before `c`, `l` after `h`, `L` before an integer conversion,
// `h` or `ll` before a floating one, the length modifiers `z` and `t`, a third `h`, an unknown
// conversion with flags, a width or a precision, and a `%` that ends the format.
#include "test.h"
int main(void) {
    int n = printf("[%lp] [%hld] [%l%] [%llp] [%Ld] [%jc] [%zu] [%td] [%hhhd] [%5k] [%-q] [%+#.3y] [%hf] [%llg] [%d] %", 7);
    nl(); pd((int16_t)n);
    return 0;
}
