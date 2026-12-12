/* uselocale: sets the current locale of the thread, which is the program, to newloc and answers the
   one it was; a null newloc only asks (POSIX.1-2024 uselocale). At first the thread uses the global
   locale, LC_GLOBAL_LOCALE, which newloc may choose again. A newloc that is neither that nor the
   locale object answers a null locale_t and EINVAL and changes nothing. Whichever is current is the
   "C" locale, so no other function reads the choice. */
#include <errno.h>
#include <locale.h>

locale_t uselocale(locale_t newloc)
{
    static locale_t current = LC_GLOBAL_LOCALE;
    locale_t was = current;

    if (newloc) {
        if (newloc != LC_GLOBAL_LOCALE && newloc != &__yalibc_c_locale) {
            errno = EINVAL;
            return (locale_t)0;
        }
        current = newloc;
    }
    return was;
}
