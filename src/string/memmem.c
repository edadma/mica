/* memmem: the first place the needlelen bytes at needle occur among the haystacklen bytes at haystack,
   or NULL; an empty needle is found at the start (POSIX.1-2024 memmem). */
#include <string.h>

void *memmem(const void *haystack, size_t haystacklen, const void *needle, size_t needlelen)
{
    const unsigned char *h = haystack;

    if (!needlelen)
        return (void *)h;
    for (; haystacklen >= needlelen; h++, haystacklen--)
        if (*h == *(const unsigned char *)needle && !memcmp(h, needle, needlelen))
            return (void *)h;
    return NULL;
}
