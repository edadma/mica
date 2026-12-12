// stdint.h before unistd.h: unistd.h's intptr_t is stdint.h's, not a second definition, so a
// pointer stored through one name reads back through the other. Prints the round trip and the
// bytes of intptr_t.
#include <stdint.h>
static intptr_t keep(void *p) { return (intptr_t)p; }
#include <unistd.h>
#include <stdio.h>
int main(void) {
    static char c;
    intptr_t i = keep(&c);
    printf("%d %u %d\n", (char *)i == &c, (unsigned)sizeof(intptr_t), INTPTR_MIN < 0);
    return 0;
}
