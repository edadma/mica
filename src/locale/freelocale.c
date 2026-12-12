/* freelocale: releases the resources of the locale object locobj (POSIX.1-2024 freelocale). The one
   locale object has none, and stays usable: newlocale and duplocale answer it again. */
#include <locale.h>

void freelocale(locale_t locobj)
{
}
