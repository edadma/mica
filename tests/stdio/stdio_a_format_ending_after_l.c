// A format ending in `l` writes it as it stands.
#include "test.h"
int main(void) {
    int a = printf("<%l"), b = printf("|%-5l");
    nl(); pd((int16_t)a); pd((int16_t)b);
    return 0;
}
