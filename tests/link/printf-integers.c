/* printf with integer and string conversions alone, in a program whose hooks are a port's: the two
   below stand where a port with weak imports leaves them when no unit of the program prints a floating
   or a wide value (README.md, Porting), null. The core's own hooks, which refer to the formatters, are
   then not linked, and nothing else may refer to a formatter: printf-integers.links names what the
   program must not link. */
#include <stdio.h>

void *const __yalibc_float_hook = 0;
void *const __yalibc_wide_hook = 0;

int main(void) {
    printf("%d %s %x\n", 42, "words", 255u);
    return 0;
}
