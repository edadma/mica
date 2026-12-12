/* mbrtoc16: the char16_t that the next bytes of s complete, from the state *ps (C11 §7.28.1.1), read
   by mbrtowc, whose "C" locale UTF-8 is every character's decoder. A character U+0000 to U+FFFF is one
   char16_t of the same value. Where wchar_t is wider than 16 bits mbrtowc also gives the characters
   U+10000 to U+10FFFF, each two char16_t: the call that reads its four bytes stores the high surrogate
   and answers 4, keeping the low one in *ps, which is then not initial; the next call reads no byte,
   stores the low surrogate, answers (size_t)-3 and leaves *ps initial. Where wchar_t is of 16 bits
   no such character is read and (size_t)-3 is never an answer. The other answers are mbrtowc's: 0 for
   a null character, the state left
   initial; the bytes that completed any other; (size_t)-2 when all n were read and the character is
   not yet complete, *ps keeping it; (size_t)-1 with errno EILSEQ for bytes that are no character. A
   character is stored in *pc16 where pc16 is not null; a null s is a null character with nothing
   stored; a null ps is this function's own state. */
#include <uchar.h>
#include <wchar.h>

/* __need's value while __wc is a low surrogate to give, more than any count of continuation bytes. */
#define LOW 0x80

size_t mbrtoc16(char16_t *restrict pc16, const char *restrict s, size_t n, mbstate_t *restrict ps)
{
    static mbstate_t own;
    wchar_t wc;
    size_t r;

    if (!ps)
        ps = &own;
#if WCHAR_MAX > 0xFFFF
    if (ps->__need == LOW) {
        ps->__need = 0;
        if (pc16 && s)
            *pc16 = (char16_t)ps->__wc;
        return (size_t)-3;
    }
#endif
    r = mbrtowc(&wc, s, n, ps);
#if WCHAR_MAX > 0xFFFF
    if (s && r < (size_t)-2 && wc > 0xFFFF) {
        ps->__wc = 0xDC00 | (wc & 0x3FF);
        ps->__need = LOW;
        wc = 0xD800 | ((wc - 0x10000) >> 10);
    }
#endif
    if (pc16 && s && r < (size_t)-2)
        *pc16 = (char16_t)wc;
    return r;
}
