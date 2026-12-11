/* setenv: the environment's variable envname set to envval (POSIX.1-2024 setenv, docs/libc.md § The
   environment): a variable already there keeps its value when overwrite is 0, and is otherwise given a
   new "name=value" string from malloc, the old one freed, so a pointer getenv answered for it is no
   longer good; a new variable is added at the end of the array, grown with realloc. Both strings are
   copied. Answers 0, or -1 with errno set: EINVAL for a null or empty envname or one holding '=',
   ENOMEM when malloc or realloc fails, which leaves the environment as it was. */
#include <errno.h>
#include <stdlib.h>
#include <string.h>

extern char **__yalibc_env;
char **__yalibc_env_find(const char *name, size_t n);

int setenv(const char *envname, const char *envval, int overwrite)
{
    size_t n, v, k = 0;
    char **e, *s;

    if (!envname || !*envname || envname[n = strcspn(envname, "=")]) {
        errno = EINVAL;
        return -1;
    }
    e = __yalibc_env_find(envname, n);
    if (e && !overwrite)
        return 0;
    v = strlen(envval);
    s = malloc(n + v + 2);
    if (!s)
        return -1;
    memcpy(s, envname, n);
    s[n] = '=';
    memcpy(s + n + 1, envval, v + 1);
    if (!e) {
        if (__yalibc_env)
            while (__yalibc_env[k])
                k++;
        e = realloc(__yalibc_env, (k + 2) * sizeof(char *));
        if (!e) {
            free(s);
            return -1;
        }
        __yalibc_env = e;
        e += k;
        e[1] = NULL;
    } else
        free(*e);
    *e = s;
    return 0;
}
