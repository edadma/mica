#include "test.h"
int main(void) {
    int a = printf("<%-"), b = printf("|%05"), c = printf("|%.");
    nl(); pd((int16_t)a); pd((int16_t)b); pd((int16_t)c);
    return 0;
}
