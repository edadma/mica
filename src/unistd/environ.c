/* environ: the environment, an array of "name=value" strings ended by a null pointer (POSIX.1-2024
   XBD 8.1, docs/libc.md § The environment). A program starts with an empty one, the array here; it
   then holds what setenv and putenv put in it, in an array from malloc, or is whatever array the
   program points environ at. */
#include <unistd.h>

static char *none[1];

char **environ = none;
