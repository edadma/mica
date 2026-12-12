/* POSIX.1-2024's pwd.h (README.md § Databases and loading): the user database, which is empty.
   getpwnam and getpwuid find no entry and answer a null pointer with errno as it was; getpwnam_r and
   getpwuid_r answer 0 with a null result; getpwent is at the end at once, and setpwent and endpwent
   do nothing. A port that has users supplies all seven together. Each function is its own member of
   the library. */
#ifndef _PWD_H
#define _PWD_H

#include <@CONFIG_HEADER@>

#ifndef __YALIBC_SIZE_T
#define __YALIBC_SIZE_T
typedef @SIZE_TYPE@ size_t;
#endif

#ifndef __YALIBC_UID_T
#define __YALIBC_UID_T
typedef unsigned int uid_t;
#endif

#ifndef __YALIBC_GID_T
#define __YALIBC_GID_T
typedef unsigned int gid_t;
#endif

/* A user's entry. */
struct passwd {
    char *pw_name;  /* the login name */
    uid_t pw_uid;   /* the user id */
    gid_t pw_gid;   /* the group id */
    char *pw_dir;   /* the initial working directory */
    char *pw_shell; /* the program used as the shell */
};

void endpwent(void);
struct passwd *getpwent(void);
struct passwd *getpwnam(const char *name);
int getpwnam_r(const char *name, struct passwd *pwd, char *buffer, size_t bufsize, struct passwd **result);
struct passwd *getpwuid(uid_t uid);
int getpwuid_r(uid_t uid, struct passwd *pwd, char *buffer, size_t bufsize, struct passwd **result);
void setpwent(void);

#endif
