// termios.h: c_cc has a subscript for each of its NCCS characters; each field's flags are bits of
// their own, a delay's values lie within its mask, and the character sizes within CSIZE; the speeds
// and the calls' actions are distinct. cfsetispeed and cfsetospeed keep a speed of B0 to B38400 in
// the structure, each its own, for cfgetispeed and cfgetospeed, and refuse any other with EINVAL,
// the structure untouched.
#include "test.h"
#include "fd_prelude.h"
#include <termios.h>
#include <errno.h>
#define E(x) (errno = 0, r = (x), pd(r), pd(errno))
int main(void) {
    static const speed_t b[] = { B0, B50, B75, B110, B134, B150, B200, B300, B600, B1200, B1800, B2400, B4800, B9600, B19200, B38400 };
    struct termios t;
    struct winsize ws;
    int r, i, j, same = 0;

    pd(NCCS); pd(sizeof t.c_cc); pd(VEOF + VEOL + VERASE + VINTR + VKILL + VMIN + VQUIT + VSTART + VSTOP + VSUSP + VTIME); eol();
    pu(BRKINT | ICRNL | IGNBRK | IGNCR | IGNPAR | INLCR | INPCK | ISTRIP | IXANY | IXOFF | IXON | PARMRK);
    pu(BRKINT + ICRNL + IGNBRK + IGNCR + IGNPAR + INLCR + INPCK + ISTRIP + IXANY + IXOFF + IXON + PARMRK); eol();
    pu(OPOST | ONLCR | OCRNL | ONOCR | ONLRET | OFDEL | OFILL | NLDLY | CRDLY | TABDLY | BSDLY | VTDLY | FFDLY);
    pu(OPOST + ONLCR + OCRNL + ONOCR + ONLRET + OFDEL + OFILL + NLDLY + CRDLY + TABDLY + BSDLY + VTDLY + FFDLY); eol();
    pu(NL0); pu(NL1); pu(NLDLY); pu(CR0); pu(CR1); pu(CR2); pu(CR3); pu(CRDLY); pu(TAB0); pu(TAB1); pu(TAB2); pu(TAB3); pu(TABDLY);
    pu(BS0); pu(BS1); pu(BSDLY); pu(VT0); pu(VT1); pu(VTDLY); pu(FF0); pu(FF1); pu(FFDLY); eol();
    pu(CS5); pu(CS6); pu(CS7); pu(CS8); pu(CSIZE);
    pu(CSIZE | CSTOPB | CREAD | PARENB | PARODD | HUPCL | CLOCAL); pu(CSIZE + CSTOPB + CREAD + PARENB + PARODD + HUPCL + CLOCAL); eol();
    pu(ECHO | ECHOE | ECHOK | ECHONL | ICANON | IEXTEN | ISIG | NOFLSH | TOSTOP);
    pu(ECHO + ECHOE + ECHOK + ECHONL + ICANON + IEXTEN + ISIG + NOFLSH + TOSTOP); eol();
    for (i = 0; i < 16; i++) for (j = 0; j < i; j++) same += b[i] == b[j];
    pd(same); pu(B0);
    pd(TCSANOW); pd(TCSADRAIN); pd(TCSAFLUSH); pd(TCIFLUSH); pd(TCOFLUSH); pd(TCIOFLUSH); pd(TCOOFF); pd(TCOON); pd(TCIOFF); pd(TCION); eol();

    memset(&t, 0, sizeof t);
    E(cfsetispeed(&t, B9600)); E(cfsetospeed(&t, B38400)); pu(cfgetispeed(&t) == B9600); pu(cfgetospeed(&t) == B38400); eol();
    E(cfsetispeed(&t, B38400 + 1)); E(cfsetospeed(&t, 9600)); E(cfsetospeed(&t, (speed_t)-1));
    pu(cfgetispeed(&t) == B9600); pu(cfgetospeed(&t) == B38400); eol();
    for (i = 0; i < 16; i++) { r = cfsetispeed(&t, b[i]) | cfsetospeed(&t, b[15 - i]); same += r || cfgetispeed(&t) != b[i] || cfgetospeed(&t) != b[15 - i]; }
    pd(same); pu(cfgetispeed(&t) == B38400); pu(cfgetospeed(&t) == B0); eol();
    ws.ws_row = 24; ws.ws_col = 80; pu(ws.ws_row + ws.ws_col);
    pd(sizeof(cc_t)); pd((cc_t)-1 > 0); pd((speed_t)-1 > 0); pd((tcflag_t)-1 > 0); eol();
    return 0;
}
