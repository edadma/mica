// wcsftime writes what strftime writes, as wide characters, beside any wide character of the format —
// the conversions that stand for formats of their own among them, and one outside the set written as
// it stands; output and its null wide character that do not fit in maxsize answer 0 (C99 §7.24.5.1).
#include "test.h"
#include "wchar_prelude.h"
#include <time.h>
int main(void) {
    struct tm t;
    wchar_t w[64];
    memset(&t, 0, sizeof t);
    t.tm_year = 124; t.tm_mday = 2; t.tm_wday = 2; t.tm_hour = 13;
    pz(wcsftime(w, 32, L"\xE9%Y-%m-%d\x20AC%%", &t)); pwn(w, 14); nl();
    pz(wcsftime(w, 14, L"\xE9%Y-%m-%d\x20AC%%", &t)); pz(wcsftime(w, 13, L"\xE9%Y-%m-%d\x20AC%%", &t));
    pz(wcsftime(w, 8, L"%A", &t)); pw(w); pz(wcsftime(w, 7, L"%A", &t)); pz(wcsftime(w, 8, L"%I %p", &t)); pw(w); nl();
    pz(wcsftime(w, 64, L"%D|%r|%Ec", &t)); pw(w); pz(wcsftime(w, 4, L"%\x416", &t)); pwn(w, 3); nl();
    return 0;
}
