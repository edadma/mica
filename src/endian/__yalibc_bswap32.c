/* __yalibc_bswap32: x with its four bytes in the other order (endian.h's be32 conversions). */
#include <endian.h>

uint32_t __yalibc_bswap32(uint32_t x)
{
    return x >> 24 | (x >> 8 & 0xFF00ul) | (x << 8 & 0xFF0000ul) | x << 24;
}
