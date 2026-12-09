/* strcasecmp: s1 and s2 compared as strcmp compares them, each byte taken as tolower takes it in the
   POSIX locale, so the 26 letters match either case and nothing else does (POSIX.1-2024
   strcasecmp). */
#include <ctype.h>
#include <strings.h>

int strcasecmp(const char *s1, const char *s2)
{
    const unsigned char *a = (const unsigned char *)s1, *b = (const unsigned char *)s2;
    int d;

    while (!(d = tolower(*a) - tolower(*b)) && *a) {
        a++;
        b++;
    }
    return d;
}
