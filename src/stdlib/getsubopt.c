/* getsubopt: takes the first suboption off the comma-separated list at *optionp (POSIX.1-2024
   getsubopt). The suboption runs to the first comma, which is overwritten with a null byte, or to
   the string's end; *optionp is left at what follows the comma, or at the end. Its name runs to its
   first '=', and *valuep is left at what follows that '=', or null where it has none — whether or not
   the name is known. Answers the index in keylistp, an array of strings ended by a null pointer, of
   the first string equal to the name, or -1 when none is. The '=' is left as it is, so the
   suboption's old start is the whole of it, name and value. */
#include <stdlib.h>
#include <string.h>

int getsubopt(char **restrict optionp, char *const *restrict keylistp, char **restrict valuep)
{
    char *s = *optionp, *end = s + strcspn(s, ",");
    size_t n;
    int i;

    if (*end)
        *end++ = 0;
    *optionp = end;
    n = strcspn(s, "=");
    *valuep = s[n] ? s + n + 1 : NULL;
    for (i = 0; keylistp[i]; i++)
        if (!strncmp(keylistp[i], s, n) && !keylistp[i][n])
            return i;
    return -1;
}
