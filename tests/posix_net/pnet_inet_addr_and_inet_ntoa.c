// inet_addr and inet_ntoa (POSIX.1-2024 inet_addr): four parts are the four bytes, from the left; the
// last of three is the last two bytes, the last of two the last three, and one alone all four; each
// part is decimal, octal after a leading 0, or hexadecimal after 0x or 0X in either case; the address
// is in network byte order. A part too great for its bytes, an empty part, a fifth part, a digit its
// base has not, a sign, a space or anything after the address answers (in_addr_t)(-1), as
// 255.255.255.255 does. inet_ntoa writes the bytes in decimal with no leading zeros, in one buffer.
#include "test.h"
#include <arpa/inet.h>
#define nl() ps(".\n")
static void ad(const char *s) {
    in_addr_t a = inet_addr(s);
    unsigned char b[4];

    memcpy(b, &a, 4); pu(b[0]); pu(b[1]); pu(b[2]); pu(b[3]); nl();
}
static void no(const char *s) { pd(inet_addr(s) == (in_addr_t)-1); }
static char *at(unsigned char a, unsigned char b, unsigned char c, unsigned char d) {
    unsigned char v[4];
    struct in_addr in;

    v[0] = a; v[1] = b; v[2] = c; v[3] = d; memcpy(&in.s_addr, v, 4);
    return inet_ntoa(in);
}
int main(void) {
    struct in_addr in;
    char *p;

    ad("1.2.3.4"); ad("255.255.255.254"); ad("0.0.0.0"); ad("1.2.772"); ad("1.131844"); ad("16909060");
    ad("0x1.02.0X3.4"); ad("0xff.0377.255.0"); ad("0x7f.1"); ad("0xFFFFFFFE"); ad("1.2.65535"); ad("1.16777215");
    ad("4294967294"); ad("010.0.0.1"); ad("0"); ad("037777777776"); ad("0xaBcDeF01"); ad("00.000.0x00.0");
    no("255.255.255.255"); no(""); no("1.2.3.4.5"); no("1.2.3.256"); no("256.1.1.1"); no("1.256.3"); no("1.2.65536");
    no("1.16777216"); no("4294967296"); no("1..2"); no(".1"); no("1."); no("1.2.3.4."); no("1.2.3.4 "); no(" 1.2.3.4");
    no("08"); no("1.09.1.1"); no("0x"); no("0x.1"); no("0xg"); no("1.2.3.a"); no("-1"); no("+1"); no("1,2");
    no("99999999999"); no("0x100000000"); no("040000000000"); nl();
    ps(at(0, 0, 0, 0)); nl(); ps(at(255, 255, 255, 255)); nl(); ps(at(10, 100, 9, 99)); nl();
    ps(at(192, 168, 1, 200)); nl(); ps(at(127, 0, 0, 1)); nl();
    p = at(1, 2, 3, 4); pd(p == at(5, 6, 7, 8)); ps(p); nl();
    in.s_addr = inet_addr("203.0.113.9"); ps(inet_ntoa(in)); putchar(' '); pd(inet_addr(inet_ntoa(in)) == in.s_addr); nl();
    return 0;
}
