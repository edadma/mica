// Every wchar_t value written by `wcrtomb` and read back by `mbrtowc` is itself, each in the bytes its
// value calls for: 128 one-byte characters, 1920 two-byte, 61440 three-byte, and the 2048 surrogates
// refused.
#include "test.h"
#include "wchar_prelude.h"
int main(void) {
    unsigned long n[4] = { 0, 0, 0, 0 };
    unsigned c = 0, bad = 0;
    char b[3];
    wchar_t back;
    mbstate_t st;
    size_t r;
    memset(&st, 0, sizeof st);
    do {
        r = wcrtomb(b, (wchar_t)c, NULL);
        if (r == (size_t)-1)
            n[0]++;
        else {
            n[r]++;
            if (mbrtowc(&back, b, r, &st) != (c ? r : 0) || back != c || r != (c < 0x80 ? 1u : c < 0x800 ? 2u : 3u))
                bad++;
        }
    } while ((uint16_t)++c);
    printf("%lu %lu %lu %lu %u\n", n[1], n[2], n[3], n[0], bad);
    return 0;
}
