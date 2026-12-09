// The wide functions take every directive of the narrow ones; c and s convert from the narrow — %c's
// byte as btowc makes it a wide character, %s's multibyte string as mbrtowc reads it, its precision and
// width counting wide characters — and %lc and %ls write wide characters as they are. A directive sits
// beside any wide character of the format, which is written as it is, and one outside the set is
// written as it stands. An encoding error writes nothing of its conversion and answers a negative
// value; the rest of the output is written (C99 §7.24.2.1p14).
#include "test.h"
#include "wchar_prelude.h"
int main(void) {
    int r = wprintf(L"%s|%.2s|%5s|%c|%-3lc|%3ls|", "h\xc3\xa9\xe2\x82\xac", "\xc3\xa9\xe2\x82\xac!", "\xc3\xa9", 'q', (wint_t)0x416, L"\xE9");
    wprintf(L"%d\n", r);
    r = wprintf(L"\xE9%d\x416%ls\x20AC%%|%y\x416|%llc|%5.1f\n", 7, L"\xFF", 2.25);
    wprintf(L"%d\n", r);
    errno = 0; r = wprintf(L"x%sy", "a\xff"); wprintf(L"|%d %d|", r < 0, errno == EILSEQ);
    errno = 0; r = wprintf(L"x%cy", 0xc3); wprintf(L"|%d %d|", r < 0, errno == EILSEQ);
    errno = 0; r = wprintf(L"x%lcy", (wint_t)0xD800); wprintf(L"|%d %d\n", r < 0, errno == EILSEQ);
    return 0;
}
