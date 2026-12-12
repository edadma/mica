/* sscanf with integer and string conversions alone, in a program whose hooks are a port's: the two
   below stand where a port with weak imports leaves them when no unit of the program reads a floating
   or a wide value (README.md, Porting), null. Nothing but the core's own hooks may refer to those
   conversions: scanf-integers.links names what the program must not link. */
#include <stdio.h>

void *const __yalibc_scan_hook = 0;
void *const __yalibc_scan_wide_hook = 0;

int main(void) {
    int n = 0;
    char word[8];

    if (sscanf("42 words", "%d %7s", &n, word) == 2 && n == 42) puts(word);
    return 0;
}
