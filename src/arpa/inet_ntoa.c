/* inet_ntoa: the AF_INET address in, in network byte order, written as four decimal numbers separated
   by '.', its bytes from the left, with no leading zeros (POSIX.1-2024 inet_ntoa, docs/libc.md
   § Internet addresses). The string is in a buffer of the function's own, written again by each
   call. */
#include <arpa/inet.h>
#include <string.h>

char *inet_ntoa(struct in_addr in)
{
    static char buf[INET_ADDRSTRLEN];
    unsigned char b[4];
    char *p = buf;
    int i;

    memcpy(b, &in.s_addr, 4);
    for (i = 0; i < 4; i++) {
        unsigned v = b[i];

        if (v >= 100)
            *p++ = (char)('0' + v / 100);
        if (v >= 10)
            *p++ = (char)('0' + v / 10 % 10);
        *p++ = (char)('0' + v % 10);
        *p++ = '.';
    }
    p[-1] = 0;
    return buf;
}
