// unistd.h alone declares intptr_t, as POSIX.1-2024's unistd.h page asks, and stdint.h after it
// declares the same type without a second definition: a pointer converted to it and back compares
// equal, it is as wide as a pointer, and stdint.h's INTPTR_MAX is its largest value. Prints the
// round trip, the bytes of intptr_t and of a pointer, and whether INTPTR_MAX fits.
#include <unistd.h>
static intptr_t keep(void *p) { return (intptr_t)p; }
#include <stdint.h>
#include <stdio.h>
int main(void) {
    static char c;
    intptr_t i = keep(&c);
    intptr_t max = (intptr_t)((uintptr_t)-1 >> 1);
    printf("%d %u %u %d\n", (char *)i == &c, (unsigned)sizeof(intptr_t), (unsigned)sizeof(void *),
           max == INTPTR_MAX);
    return 0;
}
