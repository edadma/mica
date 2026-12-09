/* strdup: a copy of s and its NUL in memory from malloc, or NULL with errno ENOMEM (POSIX.1-2024
   strdup). */
#include <stdlib.h>
#include <string.h>

char *strdup(const char *s)
{
    size_t n = strlen(s) + 1;
    char *d = malloc(n);

    return d ? memcpy(d, s, n) : NULL;
}
