// `hh` converts the promoted argument to a `signed char` or an `unsigned char`; `h` to a 16-bit
// `short`, which `int` already is.
#include "test.h"
int main(void) { printf("[%hhd] [%hhd] [%hhd] [%hhi] [%hhu] [%hhu] [%hhx] [%hhX] [%hho] [%#hhx] [%+hhd] [%05hhd]", 200, 127, -129, 0x1ff, 300u, (unsigned)UINT16_MAX, 0xabcdu, 0x1ffu, 511u, 256u, 0x180, -1); return 0; }
