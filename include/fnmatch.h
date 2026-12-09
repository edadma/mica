/* POSIX.1-2024's fnmatch.h (docs/libc.md § Pattern matching): matching a file name or a path name
   against a shell pattern. The flags have Linux's values. fnmatch is its own member of libc.b8a. */
#ifndef _FNMATCH_H
#define _FNMATCH_H

#define FNM_NOMATCH 1

#define FNM_PATHNAME 0x01
#define FNM_NOESCAPE 0x02
#define FNM_PERIOD 0x04
#define FNM_CASEFOLD 0x10
#define FNM_IGNORECASE FNM_CASEFOLD

int fnmatch(const char *pattern, const char *string, int flags);

#endif
