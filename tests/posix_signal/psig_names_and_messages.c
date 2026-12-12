// sig2str names every signal without its "SIG", the realtime ones as RTMIN, RTMIN+n, RTMAX-n and
// RTMAX, and refuses a number that is no signal, str untouched; str2sig reads every such name back,
// both realtime forms and a signal's decimal number, and refuses anything else, *pnum untouched.
// strsignal has a message for each; psignal and psiginfo write "message: text" on stderr, the
// prefix left out when it is null or empty.
#include "test.h"
#include "fd_prelude.h"
#include <signal.h>
int main(void) {
    static const char *const good[] = {"HUP", "KILL", "VTALRM", "SYS", "RTMIN", "RTMAX", "RTMIN+1", "RTMIN+6", "RTMAX-1",
        "RTMAX-6", "1", "15", "31", "32", "39", "015"};
    static const char *const bad[] = {"", "SIGHUP", "hup", "HU", "HUPX", "RTMIN+0", "RTMIN+7", "RTMAX-0", "RTMAX-7",
        "RTMIN-1", "RTMAX+1", "RTMIN+", "RTMIN+1x", "RTMINX", "RTM", "0", "16", "27", "40", "-1", "+1", "1 ", " 1",
        "1000", "99999999999"};
    char b[SIG2STR_MAX + 2];
    siginfo_t si;
    int i, n = 0, r, k;

    for (i = -1; i <= 40; i++) {
        memset(b, '#', sizeof b); b[sizeof b - 1] = 0;
        r = sig2str(i, b);
        pd(i); pd(r); ps(r == 0 ? b : b[0] == '#' ? "-" : "?"); nl();
    }
    for (i = 1; i < 40; i++)
        if (sig2str(i, b) == 0) {
            k = -1;
            if (str2sig(b, &k) != 0 || k != i || strlen(b) >= SIG2STR_MAX) { ps("bad "); pd(i); } else n++;
        }
    pd(n); eol();
    for (i = 0; i < (int)(sizeof good / sizeof good[0]); i++) { k = -7; pd(str2sig(good[i], &k)); pd(k); }
    eol();
    for (i = 0; i < (int)(sizeof bad / sizeof bad[0]); i++) { k = -7; pd(str2sig(bad[i], &k)); pd(k); }
    eol();
    for (i = 0; i <= 40; i++) { pd(i); ps(strsignal(i)); nl(); }
    ps(strsignal(-1)); nl(); ps(strsignal(32767)); nl();
    psignal(SIGINT, "prefix"); psignal(SIGTERM, ""); psignal(SIGRTMAX, NULL); psignal(0, "zero");
    si.si_signo = SIGSEGV; psiginfo(&si, "info"); psiginfo(&si, NULL);
    return 0;
}
