// ctype.h's fourteen functions of a locale object (POSIX.1-2024 isalnum_l and the rest): for a locale
// object, the POSIX locale's, each answers as its function without the locale does, for EOF and every
// value of an unsigned char — no argument differs — and the POSIX locale's classes have the sizes XBD
// 7.3.1 gives them: 62 alphanumerics, 52 letters, 2 blanks, 33 controls, 10 digits, 94 graphic and 95
// printing characters, 26 of each case, 32 punctuation characters, 6 white-space characters and 22
// hexadecimal digits; each mapping changes 26. A copy of the object answers the same.
#include "test.h"
#include "posix_prelude.h"
#include <locale.h>
static int (*const with[14])(int, locale_t) = { isalnum_l, isalpha_l, isblank_l, iscntrl_l, isdigit_l, isgraph_l, islower_l,
    isprint_l, ispunct_l, isspace_l, isupper_l, isxdigit_l, tolower_l, toupper_l };
static int (*const base[14])(int) = { isalnum, isalpha, isblank, iscntrl, isdigit, isgraph, islower, isprint, ispunct,
    isspace, isupper, isxdigit, tolower, toupper };
static void el(void) { putchar('.'); nl(); }
int main(void) {
    locale_t c = newlocale(LC_CTYPE_MASK, "POSIX", (locale_t)0), d = duplocale(c);
    int f, ch;
    for (f = 0; f < 14; f++) {
        unsigned differ = 0, count = 0;
        for (ch = -1; ch < 256; ch++) {
            int a = with[f](ch, c), b = base[f](ch), a2 = with[f](ch, d);
            if (f < 12) { if (!a != !b || !a2 != !b) differ++; if (a) count++; }
            else { if (a != b || a2 != b) differ++; if (a != ch) count++; }
        }
        pu(differ); pu(count);
    }
    el();
    pu(isalpha_l('q', c) != 0); pu(isalpha_l('1', c) != 0); pu(isdigit_l('7', c) != 0); pu(isspace_l('\v', c) != 0);
    pu(isupper_l(0xC9, c) != 0); pu(isprint_l(EOF, c) != 0); pd(tolower_l('Q', c)); pd(toupper_l('q', c)); pd(tolower_l(EOF, c));
    pd(toupper_l(0xE9, c)); pd(tolower_l('[', c)); pd(toupper_l('{', c)); el();
    return 0;
}
