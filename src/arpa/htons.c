/* htons: a 16-bit value from host byte order to network byte order, its bytes swapped (POSIX.1-2024
   htons). */
#include <arpa/inet.h>

uint16_t htons(uint16_t hostshort)
{
    return (uint16_t)(hostshort >> 8 | hostshort << 8);
}
