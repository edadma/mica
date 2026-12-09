// `getdelim` stops after the delimiter it is given, a NUL among them, and takes the delimiter as
// (unsigned char)delimiter, so a negative char and its byte are one delimiter (POSIX.1-2024 getdelim).
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    char b[12] = { 'a', 'b', ',', 'x', 0, 'a', (char)0xE9, (char)0xE9, 'r', 'e', 's', 't' }, *p = NULL;
    size_t n = 0;
    FILE *f = fmemopen(b, 12, "r");
    pd((int16_t)getdelim(&p, &n, ',', f)); ps(p); nl();
    pd((int16_t)getdelim(&p, &n, 0, f)); pd(p[0]); pd(p[1]); nl();
    pd((int16_t)getdelim(&p, &n, (signed char)0xE9, f)); pd((unsigned char)p[1]); nl();
    pd((int16_t)getdelim(&p, &n, 0xE9, f)); pd((unsigned char)p[0]); nl();
    pd((int16_t)getdelim(&p, &n, '\n', f)); ps(p); nl();
    return 0;
}
