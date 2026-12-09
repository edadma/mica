/* ntohl: a 32-bit value from network byte order, most significant byte first, to host byte order,
   least significant first (POSIX.1-2024 ntohl). */
#include <arpa/inet.h>

uint32_t ntohl(uint32_t netlong)
{
    return netlong >> 24 | (netlong >> 8 & 0xFF00ul) | (netlong << 8 & 0xFF0000ul) | netlong << 24;
}
