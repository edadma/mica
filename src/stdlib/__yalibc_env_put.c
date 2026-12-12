/* __yalibc_env_put: setenv's and putenv's way into the environment (docs/libc.md § The environment).
   A variable already there has its entry pointed at the new string and its old one dropped (unless it
   is the same string, put again). A new one
   goes at the end of the array, which is grown with realloc when it is the array this function made
   last; any other — the empty one a program starts with, or one the program pointed environ at — is
   copied into a new array from malloc and left alone, and the array made last is freed. A string of
   setenv's is first given a slot in the list of them, so nothing that can fail comes after the
   environment has changed. */
#include <stdlib.h>
#include <string.h>
#include "__env.h"

static char **made;

int __yalibc_env_put(char *s, size_t n, int mine)
{
    size_t k = 0, i = 0;
    char **e, **a;

    if (mine) {
        while (i < __yalibc_env_owns && __yalibc_env_own[i])
            i++;
        if (i == __yalibc_env_owns) {
            a = realloc(__yalibc_env_own, (i + 1) * sizeof(char *));
            if (!a)
                return -1;
            __yalibc_env_own = a;
            a[__yalibc_env_owns++] = NULL;
        }
    }
    e = __yalibc_env_find(s, n);
    if (e) {
        if (*e != s)
            __yalibc_env_drop(*e);
    } else {
        if (environ)
            while (environ[k])
                k++;
        if (made && environ == made)
            a = realloc(made, (k + 2) * sizeof(char *));
        else {
            a = malloc((k + 2) * sizeof(char *));
            if (a) {
                if (k)
                    memcpy(a, environ, k * sizeof(char *));
                free(made);
            }
        }
        if (!a)
            return -1;
        environ = made = a;
        e = a + k;
        e[1] = NULL;
    }
    if (mine)
        __yalibc_env_own[i] = s;
    *e = s;
    return 0;
}
