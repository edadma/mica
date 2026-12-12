// `wcslcpy` copies at most dstsize - 1 wide characters and a null one, none at all for dstsize 0, and
// answers src's length; `wcslcat` appends within dstsize and answers the length it tried to make —
// dstsize plus src's length, nothing written, where dst holds no null one within dstsize: a source
// that fits, exactly fits and is over, the empty one, and sizes 0, 1 and dst's own length
// (POSIX.1-2024 wcslcpy, wcslcat).
#include "test.h"
#include "text_prelude.h"
#include <wchar.h>
static wchar_t b[6];
static void pw(uint16_t n) { uint16_t i; for (i = 0; i < n; i++) pu(b[i]); nl(); }
static void ab(void) { wmemset(b, L'x', 6); b[0] = L'a'; b[1] = L'b'; b[2] = 0; }
int main(void) {
    wmemset(b, L'x', 6); pd(wcslcpy(b, L"abc", 6)); pw(6);
    wmemset(b, L'x', 6); pd(wcslcpy(b, L"abcde", 6)); pw(6);
    wmemset(b, L'x', 6); pd(wcslcpy(b, L"abcdef", 6)); pw(6);
    wmemset(b, L'x', 6); pd(wcslcpy(b, L"", 6)); pw(2);
    wmemset(b, L'x', 6); pd(wcslcpy(b, L"abc", 0)); pw(1);
    wmemset(b, L'x', 6); pd(wcslcpy(b, L"abc", 1)); pw(2);
    ab(); pd(wcslcat(b, L"cd", 6)); pw(6);
    ab(); pd(wcslcat(b, L"cde", 6)); pw(6);
    ab(); pd(wcslcat(b, L"cdef", 6)); pw(6);
    ab(); pd(wcslcat(b, L"cd", 3)); pw(4);
    ab(); pd(wcslcat(b, L"cd", 2)); pw(4);
    ab(); pd(wcslcat(b, L"cd", 0)); pw(3);
    ab(); pd(wcslcat(b, L"", 6)); pw(4);
    return 0;
}
