/* POSIX.1-2024's libgen.h: the last component of a path name and the
   directory holding it. Both may write into the string they are given, as POSIX allows, and may
   answer a pointer into it. Each function is its own member of the library. */
#ifndef _LIBGEN_H
#define _LIBGEN_H

char *basename(char *path);
char *dirname(char *path);

#endif
