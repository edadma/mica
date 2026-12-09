// htonl and htons put a host value into network byte order — most significant byte first in memory —
// and ntohl and ntohs take it back (POSIX.1-2024 htonl).
#include "test.h"
#include "posix_prelude.h"
#include <arpa/inet.h>
int main(void) {
    uint32_t l = htonl(0x01020304ul);
    uint16_t s = htons(0x0102);
    pm(&l, 4); pm(&s, 2);
    printf("%lx %x %lx %x \n", (unsigned long)ntohl(l), (unsigned)ntohs(s), (unsigned long)htonl(0xFF000000ul), (unsigned)ntohs(0xFF00));
    return 0;
}
