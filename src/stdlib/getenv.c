/* getenv: the value of the environment's variable name, or NULL (C99 §7.20.4.5, POSIX.1-2024 getenv,
   docs/libc.md § The environment). The environment is the array environ points at, "name=value"
   strings ended by a null pointer: empty when a program starts, then what setenv and putenv put in
   it or what the program points environ at; a null environ is an empty one. A name holding '='
   names nothing. */
#include <stdlib.h>
#include <string.h>

extern char **environ;

/* The entry of the environment whose name is the n bytes at name, or NULL. */
char **__yalibc_env_find(const char *name, size_t n)
{
    char **e = environ;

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
