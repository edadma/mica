// Every value below U+10000 written by c16rtomb and by c32rtomb and read back by mbrtoc16 and by
// mbrtoc32 is itself, in the bytes its value calls for: 128 one-byte characters, 1920 two-byte and
// 61440 three-byte; of the 2048 surrogates, the 1024 low ones refused by c16rtomb and the 1024 high
// ones taken into the state (0), each followed by a low one that is refused, and all 2048 refused by
// c32rtomb. No read answers (size_t)-3. Past U+FFFF c32rtomb refuses each plane's first and last
// value, 32, and U+10FFFF's successor. Where wchar_t is wider than 16 bits (the `.wchar32.out`) the
// low surrogate after each high one completes a character of four bytes instead, and past U+FFFF
// c32rtomb refuses U+10FFFF's successor alone.
#include "test.h"
#include "wchar_prelude.h"
#include <uchar.h>
int main(void) {
    unsigned long n[4] = { 0, 0, 0, 0 }, high = 0, k, past = 0;
    unsigned c = 0, bad = 0, three = 0;
    char b[4];
    char16_t h;
    char32_t d;
    mbstate_t st, sr;
    size_t r, r2;
    memset(&st, 0, sizeof st);
    memset(&sr, 0, sizeof sr);
    do {
        int sur = c >= 0xD800 && c < 0xE000;
        r = c16rtomb(b, (char16_t)c, &st);
        if (r == 0 && c) {
            high++;
            if (c16rtomb(b, 0xDC00, &st) != (WCHAR_MAX > 0xFFFF ? 4 : (size_t)-1) || !mbsinit(&st))
                bad++;
        } else if (r == (size_t)-1)
            n[0]++;
        else {
            n[r]++;
            r2 = mbrtoc16(&h, b, r, &sr);
            if (r2 == (size_t)-3)
                three++;
            if (r2 != (c ? r : 0) || h != c || r != (c < 0x80 ? 1u : c < 0x800 ? 2u : 3u))
                bad++;
            r2 = mbrtoc32(&d, b, r, &sr);
            if (r2 != (c ? r : 0) || d != c)
                bad++;
        }
        if (c32rtomb(b, c, &st) != (sur ? (size_t)-1 : r) || sur != (r == (size_t)-1 || (r == 0 && c)))
            bad++;
    } while ((uint16_t)++c);
    for (k = 0x10000; k <= 0x100000; k += 0x10000)
        past += (c32rtomb(b, k, &st) == (size_t)-1) + (c32rtomb(b, k + 0xFFFF, &st) == (size_t)-1);
    past += c32rtomb(b, 0x110000, &st) == (size_t)-1;
    printf("%lu %lu %lu %lu %lu %u %lu %u\n", n[1], n[2], n[3], n[0], high, three, past, bad);
    return 0;
}
