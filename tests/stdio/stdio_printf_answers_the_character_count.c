#include "test.h"
int main(void) {
    int a = printf("abc"), b = printf("%5d|", 3), c = printf(""), d = printf("%s", "");
    nl(); pd((int16_t)a); pd((int16_t)b); pd((int16_t)c); pd((int16_t)d);
    return 0;
}
