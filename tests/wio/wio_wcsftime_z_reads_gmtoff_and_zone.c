// wcsftime's %z and %Z read tm_gmtoff and tm_zone as strftime's do (POSIX.1-2024 strftime), the
// zone's bytes written each as the wide character of its value; a negative tm_isdst writes no
// characters for either and a null tm_zone none for %Z; a zone that does not fit answers 0.
#include "test.h"
#include "wchar_prelude.h"
#include <time.h>
int main(void) {
    struct tm t;
    wchar_t w[32];
    memset(&t, 0, sizeof t);
    t.tm_year = 124; t.tm_mday = 2;
    t.tm_gmtoff = -12600; t.tm_zone = "NST";
    pz(wcsftime(w, 32, L"\x20AC%z %Z", &t)); pwn(w, 11); ps("."); nl();
    t.tm_gmtoff = 20700; t.tm_zone = "Z\xE9";
    pz(wcsftime(w, 32, L"%Z%z", &t)); pwn(w, 8); ps("."); nl();
    t.tm_isdst = -1;
    pz(wcsftime(w, 32, L"<%z%Z>", &t)); pw(w);
    t.tm_isdst = 0; t.tm_zone = 0;
    pz(wcsftime(w, 32, L"<%Z>", &t)); pw(w);
    t.tm_zone = "AB";
    pz(wcsftime(w, 7, L"%z%Z", &t)); pz(wcsftime(w, 8, L"%z%Z", &t)); pw(w); ps("."); nl();
    return 0;
}
