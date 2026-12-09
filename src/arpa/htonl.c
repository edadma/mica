/* htonl: a 32-bit value from host byte order, least significant byte first, to network byte order,
   most significant first (POSIX.1-2024 htonl). */
#include <arpa/inet.h>

uint32_t htonl(uint32_t hostlong)
{
    return hostlong >> 24 | (hostlong >> 8 & 0xFF00ul) | (hostlong << 8 & 0xFF0000ul) | hostlong << 24;
}
