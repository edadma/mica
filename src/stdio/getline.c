/* getline: getdelim with the newline as the delimiter (POSIX.1-2024 getline). */
#include <stdio.h>

ssize_t getline(char **restrict lineptr, size_t *restrict n, FILE *restrict stream)
{
    return getdelim(lineptr, n, '\n', stream);
}
