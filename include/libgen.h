/* POSIX.1-2024's libgen.h (docs/libc.md § Path names): the last component of a path name and the
   directory holding it. Both may write into the string they are given, as POSIX allows, and may
   answer a pointer into it. Each function is its own member of libc.b8a. */
#ifndef _LIBGEN_H
#define _LIBGEN_H

char *basename(char *path);
char *dirname(char *path);

#endif
