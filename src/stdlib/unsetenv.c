/* unsetenv: the environment's variable name taken out — every entry of that name — and the entries
   after it moved up; nothing when it is not there (POSIX.1-2024 unsetenv, docs/libc.md § The
   environment). A string setenv made is freed; putenv's and the program's own are left alone.
   Answers 0, or -1 with errno EINVAL for a null or empty name or one holding '='. */
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include "__env.h"

int unsetenv(const char *name)
{
    size_t n;
    char **e;

    if (!name || !*name || name[n = strcspn(name, "=")]) {
        errno = EINVAL;
        return -1;
    }
    while ((e = __yalibc_env_find(name, n))) {
        __yalibc_env_drop(*e);
        do
            e[0] = e[1];
        while (*e++);
    }
    return 0;
}
