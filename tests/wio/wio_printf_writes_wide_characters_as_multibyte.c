// %ls writes its wide string's multibyte characters, its precision counting bytes and never cutting a
// character; %lc its character as %ls writes a string of it, so %lc of 0 writes nothing; the width
// counts bytes. A character wcrtomb refuses is an encoding error: errno EILSEQ and a negative answer.
// ll before c or s is outside the set and written as it stands (C99 §7.19.6.1p7-8, p14).
#include "test.h"
#include "wchar_prelude.h"
int main(void) {
    char b[40];
    pd(sprintf(b, "%ls|%.3ls|%.2ls|%.1ls|%5lc|%-3lc|", L"h\xE9\x20AC", L"\xE9\x20AC", L"\xE9\x20AC", L"\xE9", (wint_t)0xE9, (wint_t)'x')); ps(b); nl();
    pd(sprintf(b, "a%lcb%.0lsc%llcd", (wint_t)0, L"x", 65)); ps(b); nl();
    errno = 0; pd(sprintf(b, "%ls", L"a\xD800") < 0); pd(errno == EILSEQ);
    errno = 0; pd(snprintf(b, 4, "x%lcy", (wint_t)0xDC00) < 0); pd(errno == EILSEQ);
    pd(printf("%ls%d", L"\x416", 5)); nl();
    return 0;
}
