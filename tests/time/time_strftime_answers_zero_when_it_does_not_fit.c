// strftime answers 0 when the characters and the null character do not fit in maxsize, and the count
// without it when they do; a maxsize of 0 is written nothing. A conversion C99 does not define is
// written as it stands, and a lone % at the end as itself.
#include "test.h"
#include "time_time_prelude.h"
int main(void) {
    struct tm t = mk(124, 1, 29, 13, 5, 9, 0);
    char b[32];
    mktime(&t);
    b[0] = 'x'; pll(strftime(b, 0, "", &t)); putchar(b[0]); nl();
    pll(strftime(b, 1, "", &t)); pd(b[0]); pll(strftime(b, 1, "a", &t)); pll(strftime(b, 2, "a", &t)); ps(b); nl();
    pll(strftime(b, 4, "%Y", &t)); pll(strftime(b, 5, "%Y", &t)); ps(b); nl();
    pll(strftime(b, 24, "%c", &t)); pll(strftime(b, 25, "%c", &t)); ps(b); nl();
    pll(strftime(b, 9, "%n%A", &t)); pll(strftime(b, 10, "%n%A", &t)); nl();
    pll(strftime(b, sizeof b, "%q|%E%|%", &t)); ps(b); nl();
    return 0;
}
