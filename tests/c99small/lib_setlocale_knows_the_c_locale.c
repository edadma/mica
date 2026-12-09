// `setlocale` knows "C" alone: "C" and "" select it, NULL asks, any other name and any category that
// is no LC_ macro answer NULL, changing nothing (C99 §7.11.1.1).
#include "test.h"
#include <locale.h>
static void q(const char *s) { ps(s ? s : "N"); putchar(' '); }
int main(void) {
    q(setlocale(LC_ALL, NULL)); q(setlocale(LC_ALL, "C")); q(setlocale(LC_ALL, "")); q(setlocale(LC_ALL, "fr"));
    q(setlocale(LC_NUMERIC, "POSIX")); q(setlocale(LC_CTYPE, "c")); q(setlocale(LC_TIME, "C.UTF-8"));
    q(setlocale(LC_COLLATE, "CC")); q(setlocale(LC_ALL, NULL)); nl();
    q(setlocale(LC_COLLATE, "C")); q(setlocale(LC_CTYPE, "")); q(setlocale(LC_MONETARY, NULL)); q(setlocale(LC_NUMERIC, "C"));
    q(setlocale(LC_TIME, NULL)); q(setlocale(6, "C")); q(setlocale(-1, NULL)); q(setlocale(100, "")); nl();
    pd(LC_ALL); pd(LC_COLLATE); pd(LC_CTYPE); pd(LC_MONETARY); pd(LC_NUMERIC); pd(LC_TIME); nl();
    return 0;
}
