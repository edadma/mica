/* c16rtomb: the character c16 gives or completes written into s as the "C" locale's UTF-8, answering
   the number of bytes (C11 §7.28.1.2, with C17's DR 488), by wcrtomb, whose encoder it is. A high
   surrogate D800-DBFF begins a character and completes none: it stores nothing, answers 0, and is
   marked in *ps. What follows it cannot complete a character of the encoding: its partner, a low
   surrogate DC00-DFFF, would make one past U+FFFF, which the encoding does not have, and anything else
   leaves it unpaired, so whatever comes next answers (size_t)-1 with errno EILSEQ, writes nothing, and
   leaves *ps initial. A low surrogate with no high one before it is EILSEQ too. A null s is a null
   character, 1 byte from the initial state; a null ps is this function's own state. */
#include <uchar.h>
#include <wchar.h>
#include <errno.h>

size_t c16rtomb(char *restrict s, char16_t c16, mbstate_t *restrict ps)
{
    static mbstate_t own;

    if (!ps)
        ps = &own;
    if (!s)
        c16 = 0;
    if (ps->__need) {
        ps->__need = 0;
        errno = EILSEQ;
        return (size_t)-1;
    }
    if (c16 >= 0xD800 && c16 < 0xDC00) {
        ps->__need = 1;
        return 0;
    }
    return wcrtomb(s, c16, ps);
}
