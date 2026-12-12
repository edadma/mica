/* mkstemp: mkostemp with no flags (POSIX.1-2024 mkdtemp, docs/libc.md § Paths): a file made and
   opened for reading and writing under template with its XXXXXX written over. Answers the descriptor,
   or -1 with mkostemp's errno. */
#include <stdlib.h>

int mkstemp(char *template)
{
    return mkostemp(template, 0);
}
