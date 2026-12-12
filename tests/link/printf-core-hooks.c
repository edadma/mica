/* printf with integer conversions alone over the core's own hooks, which refer to the floating and the
   wide formatters (README.md, Porting: "any program using printf links it"). The formatters come, and
   no family beyond what they call: printf-core-hooks.links names both. */
#include <stdio.h>

int main(void) {
    printf("%d\n", 42);
    return 0;
}
