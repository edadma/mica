/* uname: stores the names of the system the program runs on and answers 0 (POSIX.1-2024). The
   system is the library itself, "yalibc"; the node "localhost", as gethostname has it; the release
   and the version empty, the library carrying no number of either; the machine the port's name,
   __port.h's __YALIBC_MACHINE, or empty for a port that gives none. A port's name is cut to the
   field's 15 characters. */
#include "__port.h"
#include <sys/utsname.h>

#ifndef __YALIBC_MACHINE
#define __YALIBC_MACHINE ""
#endif

static void put(char *field, const char *s)
{
    int i;

    for (i = 0; i < 15 && s[i]; i++)
        field[i] = s[i];
    field[i] = 0;
}

int uname(struct utsname *name)
{
    put(name->sysname, "yalibc");
    put(name->nodename, "localhost");
    put(name->release, "");
    put(name->version, "");
    put(name->machine, __YALIBC_MACHINE);
    return 0;
}
