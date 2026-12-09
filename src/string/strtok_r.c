/* strtok_r: strtok with its place kept at *state rather than in a static, so that each sequence of
   calls is its own (POSIX.1-2024 strtok_r): the next token of s, or with s NULL of the string *state
   left off in — delimiters skipped, the token running to the next delimiter, which is written over
   with a NUL, or to the end — or NULL when there is none, after which a NULL s gives NULL until a new
   string. */
#include <string.h>

char *strtok_r(char *restrict s, const char *restrict sep, char **restrict state)
{
    char *next;

    if (!s && !(s = *state))
        return NULL;
    s += strspn(s, sep);
    if (!*s) {
        *state = NULL;
        return NULL;
    }
    next = s + strcspn(s, sep);
    if (*next)
        *next++ = '\0';
    else
        next = NULL;
    *state = next;
    return s;
}
