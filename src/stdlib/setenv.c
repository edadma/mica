/* setenv: the environment's variable envname set to envval (POSIX.1-2024 setenv, docs/libc.md § The
   environment): a variable already there keeps its value when overwrite is 0, and is otherwise given a
   new "name=value" string from malloc; the old one is freed if setenv made it, so a pointer getenv
   answered for it is no longer good, and left alone if it is putenv's or the program's own. A new
   variable is added at the end of the array, which is grown. Both strings are copied. Answers 0, or -1
   with errno set: EINVAL for a null or empty envname or one holding '=', ENOMEM when malloc or
   realloc fails, which leaves the environment as it was. */
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include "__env.h"

int setenv(const char *envname, const char *envval, int overwrite)
{
    size_t n, v;
    char *s;

    if (!envname || !*envname || envname[n = strcspn(envname, "=")]) {
        errno = EINVAL;
        return -1;
    }
    if (!overwrite && __yalibc_env_find(envname, n))
        return 0;
    v = strlen(envval);
    s = malloc(n + v + 2);
    if (!s)
        return -1;
    memcpy(s, envname, n);
    s[n] = '=';
    memcpy(s + n + 1, envval, v + 1);
    if (__yalibc_env_put(s, n, 1)) {
        free(s);
        return -1;
    }
    return 0;
}
