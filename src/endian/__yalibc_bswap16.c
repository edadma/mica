/* __yalibc_bswap16: x with its two bytes in the other order (endian.h's be16 conversions). */
#include <endian.h>

uint16_t __yalibc_bswap16(uint16_t x)
{
    return (uint16_t)(x >> 8 | x << 8);
}
