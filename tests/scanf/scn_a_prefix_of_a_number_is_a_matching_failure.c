// An item that only begins a number — a sign alone, `0x` with no digit after it — is a matching
// failure, its characters read: one character of look-ahead is all that is pushed back (C99
// §7.19.6.2p9), so `0xg` leaves the `g` and `-z` the `z`.
#include "test.h"
#include "scan_prelude.h"
int main(void) {
    int a = 7;
    char s[8];
    pd(sscanf("0x", "%x", &a)); pd(sscanf("0x", "%i", &a)); pd(sscanf("0X ", "%x", &a)); pd(sscanf("-", "%d", &a));
    pd(sscanf("- 5", "%d", &a)); pd(sscanf("+x", "%u", &a)); pd(sscanf("x", "%d", &a)); pd(sscanf("+", "%i", &a)); pd(a); nl();
    pd(scanf("%x", &a)); pd(getchar()); pd(scanf("%d", &a)); pd(getchar());
    pd(scanf("%d", &a)); pd(a); pd(getchar()); pd(scanf("%s", s)); ps(s); pd(scanf("%d", &a)); pd(feof(stdin) != 0); nl();
    return 0;
}
