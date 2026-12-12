/* putenv: string itself, "name=value", made part of the environment, in place of the variable of that
   name or as a new one, so that changing the string afterwards changes the environment; it is never
   copied and never freed (POSIX.1-2024 putenv, docs/libc.md § The environment). A string with no '='
   is a name, and its variable is removed, as unsetenv removes it. Answers 0, or a nonzero value with
   errno set: ENOMEM when the array cannot grow, which leaves the environment as it was, EINVAL for an
   empty string. */
#include <stdlib.h>
#include <string.h>
#include "__env.h"

int putenv(char *string)
{
    size_t n = strcspn(string, "=");

    if (!string[n])
        return unsetenv(string);
    return __yalibc_env_put(string, n, 0);
}
