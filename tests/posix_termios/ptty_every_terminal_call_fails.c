// No system stub reaches a terminal's modes, queues, size, name or process group, so each call
// fails, and says why: on a terminal (stdin here) ENOSYS, or EINVAL for an action that is none, and
// ENOTTY from the calls that ask for the controlling terminal, the process having none; on a file
// ENOTTY; on a descriptor that is not open EBADF. ttyname_r answers the error and leaves errno and
// its buffer alone; nothing is written through a pointer. ctermid's path is the empty string.
#include "test.h"
#include "fd_prelude.h"
#include <termios.h>
#include <unistd.h>
#include <errno.h>
#define E(x) (errno = 0, r = (x), pd(r), pd(errno))
static void all(int fd) {
    struct termios t;
    struct winsize w;
    char name[16];
    char *p;
    int r;

    memset(&t, 0x55, sizeof t); memset(&w, 0x55, sizeof w); strcpy(name, "untouched");
    E(tcgetattr(fd, &t)); E(tcsetattr(fd, TCSANOW, &t)); E(tcsetattr(fd, TCSADRAIN, &t)); E(tcsetattr(fd, TCSAFLUSH, &t));
    E(tcsetattr(fd, TCSAFLUSH + 1, &t)); E(tcsetattr(fd, -1, &t)); eol();
    E(tcdrain(fd)); E(tcflow(fd, TCOOFF)); E(tcflow(fd, TCION)); E(tcflow(fd, TCION + 1)); E(tcflow(fd, -1)); eol();
    E(tcflush(fd, TCIFLUSH)); E(tcflush(fd, TCIOFLUSH)); E(tcflush(fd, TCIOFLUSH + 1)); E(tcflush(fd, -1)); E(tcsendbreak(fd, 0)); eol();
    E(tcgetwinsize(fd, &w)); E(tcsetwinsize(fd, &w)); E(tcgetsid(fd)); E(tcgetpgrp(fd)); E(tcsetpgrp(fd, getpid())); eol();
    errno = 0; p = ttyname(fd); pd(p == NULL); pd(errno); E(ttyname_r(fd, name, sizeof name)); ps(name); putchar(' ');
    pd(t.c_cc[0]); pd(t.c_iflag == (tcflag_t)0x55555555UL); pd(w.ws_col == 0x5555); eol();
}
int main(void) {
    char b[L_ctermid + 2] = "zz";
    char *p;

    all(0); all(1); all(9); all(-1);
    p = ctermid(b); pd(p == b); pd(b[0]); pd(b[1]);
    p = ctermid(NULL); pd(p != NULL); pd(*p); pd(p == ctermid(NULL)); pd(L_ctermid); eol();
    return 0;
}
