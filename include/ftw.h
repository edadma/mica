/* POSIX.1-2024's ftw.h (docs/libc.md § Directories): a walk of a file tree. It brings sys/stat.h
   with it, as the page allows, for struct stat and the file types of a mode. nftw is a member of the
   library. */
#ifndef _FTW_H
#define _FTW_H

#include <sys/stat.h>

/* Where the walk is: the offset of the file's name in the path nftw hands its function, and how far
   below the starting file it lies (0 for that file). */
struct FTW {
    int base;
    int level;
};

/* What the walk found: a file that is no directory, a directory, a directory that cannot be read, a
   directory whose files have been visited (FTW_DEPTH), a file whose status is refused, a symbolic
   link (FTW_PHYS) and a symbolic link naming no file. */
#define FTW_F 0
#define FTW_D 1
#define FTW_DNR 2
#define FTW_NS 3
#define FTW_SL 4
#define FTW_DP 5
#define FTW_SLN 6

/* How to walk. */
#define FTW_PHYS 1
#define FTW_MOUNT 2
#define FTW_CHDIR 4
#define FTW_DEPTH 8
#define FTW_XDEV 16

int nftw(const char *path, int (*fn)(const char *, const struct stat *, int, struct FTW *), int fd_limit, int flags);

#endif
