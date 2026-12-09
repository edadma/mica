/* strncasecmp: strcasecmp of at most the first n bytes of s1 and s2; 0 when n is 0 (POSIX.1-2024
   strncasecmp). */
#include <ctype.h>
#include <strings.h>

int strncasecmp(const char *s1, const char *s2, size_t n)
{
    const unsigned char *a = (const unsigned char *)s1, *b = (const unsigned char *)s2;
    int d = 0;

    while (n-- && !(d = tolower(*a) - tolower(*b)) && *a) {
        a++;
        b++;
    }
    return d;
}
