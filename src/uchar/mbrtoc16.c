/* mbrtoc16: the char16_t that the next bytes of s complete, from the state *ps (C11 §7.28.1.1), read
   by mbrtowc, whose "C" locale UTF-8 is every character's decoder: each character it gives is U+0000
   to U+FFFF but the surrogates, one char16_t of the same value, so the second char16_t of a character,
   (size_t)-3, is never an answer. The answers are mbrtowc's: 0 for a null character, the state left
   initial; the bytes that completed any other; (size_t)-2 when all n were read and the character is
   not yet complete, *ps keeping it; (size_t)-1 with errno EILSEQ for bytes that are no character. A
   character is stored in *pc16 where pc16 is not null; a null s is a null character with nothing
   stored; a null ps is this function's own state. */
#include <uchar.h>
#include <wchar.h>

size_t mbrtoc16(char16_t *restrict pc16, const char *restrict s, size_t n, mbstate_t *restrict ps)
{
    static mbstate_t own;
    wchar_t wc;
    size_t r = mbrtowc(&wc, s, n, ps ? ps : &own);

    if (pc16 && s && r < (size_t)-2)
        *pc16 = (char16_t)wc;
    return r;
}
