/* getenv: the value of the environment's variable name, or NULL (C99 §7.20.4.5, POSIX.1-2024 getenv,
   docs/libc.md § The environment). A Bitty8 program starts with no environment; it holds what setenv
   puts in it: __yalibc_env, null until the first setenv, is an array from malloc of "name=value"
   strings, each from malloc, ended by a null pointer. A name holding '=' names nothing. */
#include <stdlib.h>
#include <string.h>

char **__yalibc_env;

/* The entry of the environment whose name is the n bytes at name, or NULL. */
char **__yalibc_env_find(const char *name, size_t n)
{
    char **e = __yalibc_env;

    if (e)
        for (; *e; e++)
            if (!strncmp(*e, name, n) && (*e)[n] == '=')
                return e;
    return NULL;
}

char *getenv(const char *name)
{
    size_t n = strcspn(name, "=");
    char **e;

    if (name[n])
        return NULL;
    e = __yalibc_env_find(name, n);
    return e ? *e + n + 1 : NULL;
}
