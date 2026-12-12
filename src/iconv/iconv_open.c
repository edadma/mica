/* iconv_open: a descriptor for converting from the codeset fromcode to the codeset tocode
   (POSIX.1-2024 iconv_open). The names, in either case: "UTF-8", "ASCII" with its other names
   "US-ASCII" and "ANSI_X3.4-1968", "ISO-8859-1", "UTF-16BE", "UTF-16LE", "UTF-32BE", "UTF-32LE", and
   "" for the locale's codeset, UTF-8. Any other name — one with a "//" suffix among them — answers
   (iconv_t)-1 with errno EINVAL. The descriptor takes no memory and no slot. */
#include <errno.h>
#include <iconv.h>
#include <stdint.h>
#include <strings.h>
#include "__iconv.h"

static const char *const names[] = {"UTF-8", "ASCII", "ISO-8859-1", "UTF-16BE", "UTF-16LE", "UTF-32BE", "UTF-32LE",
                                    "US-ASCII", "ANSI_X3.4-1968", ""};

/* The codeset of the name, or 7 for a name of none. */
static unsigned codeset(const char *name)
{
    unsigned i;

    for (i = 0; i < sizeof names / sizeof names[0]; i++)
        if (!strcasecmp(name, names[i]))
            return i < 7 ? i : i < 9 ? __YALIBC_ICONV_ASCII : __YALIBC_ICONV_UTF8;
    return 7;
}

iconv_t iconv_open(const char *tocode, const char *fromcode)
{
    unsigned to = codeset(tocode), from = codeset(fromcode);

    if (to == 7 || from == 7) {
        errno = EINVAL;
        return (iconv_t)-1;
    }
    return (iconv_t)(uintptr_t)(__YALIBC_ICONV_CD + 16 * from + to);
}
