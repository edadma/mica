/* swprintf and swscanf with integer conversions alone, in a program whose hooks are a port's: the two
   below stand where a port with weak imports leaves them when no unit of the program prints or reads
   a floating value (README.md, Porting), null. Nothing but the core's own hooks may refer to those
   conversions: wide-integers.links names what the program must not link. */
#include <stdio.h>
#include <wchar.h>

void *const __yalibc_float_hook = 0;
void *const __yalibc_wscan_hook = 0;

int main(void) {
    wchar_t line[16];
    int n = 0;

    if (swprintf(line, 16, L"%d", 42) == 2 && swscanf(line, L"%d", &n) == 1 && n == 42) puts("42");
    return 0;
}
