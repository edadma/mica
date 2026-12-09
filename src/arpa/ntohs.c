/* ntohs: a 16-bit value from network byte order to host byte order, its bytes swapped (POSIX.1-2024
   ntohs). */
#include <arpa/inet.h>

uint16_t ntohs(uint16_t netshort)
{
    return (uint16_t)(netshort >> 8 | netshort << 8);
}
