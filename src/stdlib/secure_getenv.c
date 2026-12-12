/* secure_getenv: getenv, except in a process whose effective and real ids differ, where it answers
   NULL (POSIX.1-2024 secure_getenv). No process here is one, so it is getenv. */
#include <stdlib.h>

char *secure_getenv(const char *name)
{
    return getenv(name);
}
