/* __yalibc_env_drop: a string leaving the environment is freed only if setenv made it (docs/libc.md
   § The environment). putenv's strings are the caller's, and so are those of an array the program
   pointed environ at, so setenv's are kept in a list: __yalibc_env_own, __yalibc_env_owns slots from
   malloc, a null slot free for the next. */
#include <stdlib.h>
#include "__env.h"

char **__yalibc_env_own;
size_t __yalibc_env_owns;

void __yalibc_env_drop(char *s)
{
    size_t i;

    for (i = 0; i < __yalibc_env_owns; i++)
        if (__yalibc_env_own[i] == s) {
            __yalibc_env_own[i] = NULL;
            free(s);
            return;
        }
}
