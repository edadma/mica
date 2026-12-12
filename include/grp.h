/* POSIX.1-2024's grp.h (docs/libc.md § Databases and loading): the group database, which is empty.
   getgrgid and getgrnam find no entry and answer a null pointer with errno as it was; getgrgid_r and
   getgrnam_r answer 0 with a null result; getgrent is at the end at once, and setgrent and endgrent
   do nothing. A port that has groups supplies all seven together. Each function is its own member of
   libc.b8a. */
#ifndef _GRP_H
#define _GRP_H

#include <@CONFIG_HEADER@>

#ifndef __YALIBC_SIZE_T
#define __YALIBC_SIZE_T
typedef @SIZE_TYPE@ size_t;
#endif

#ifndef __YALIBC_GID_T
#define __YALIBC_GID_T
typedef unsigned int gid_t;
#endif

/* A group's entry. */
struct group {
    char *gr_name; /* the group's name */
    gid_t gr_gid;  /* the group id */
    char **gr_mem; /* the members' names, ended by a null pointer */
};

void endgrent(void);
struct group *getgrent(void);
struct group *getgrgid(gid_t gid);
int getgrgid_r(gid_t gid, struct group *grp, char *buffer, size_t bufsize, struct group **result);
struct group *getgrnam(const char *name);
int getgrnam_r(const char *name, struct group *grp, char *buffer, size_t bufsize, struct group **result);
void setgrent(void);

#endif
