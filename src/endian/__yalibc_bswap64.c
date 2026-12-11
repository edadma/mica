/* __yalibc_bswap64: x with its eight bytes in the other order (endian.h's be64 conversions). */
#include <endian.h>

uint64_t __yalibc_bswap64(uint64_t x)
{
    uint64_t r = 0;
    int i;

    for (i = 0; i < 8; i++) {
        r = r << 8 | (x & 0xFF);
        x >>= 8;
    }
    return r;
}
