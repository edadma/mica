/* POSIX.1-2024's utmpx.h (README.md § Databases and loading): the user accounting database. The
   one process has none: the three functions that read it answer a null pointer, there being no entry,
   setutxent and endutxent do nothing, and pututxline answers a null pointer with errno ENOSYS. A port
   that keeps the database supplies all six together. Each function is its own member of the library. */
#ifndef _UTMPX_H
#define _UTMPX_H

#ifndef __YALIBC_PID_T
#define __YALIBC_PID_T
typedef int pid_t;
#endif

#ifndef __YALIBC_TIME_T
#define __YALIBC_TIME_T
typedef long long time_t;
#endif

#ifndef __YALIBC_SUSECONDS_T
#define __YALIBC_SUSECONDS_T
typedef long suseconds_t;
#endif

/* A time in seconds and microseconds, as sys/time.h has it. */
#ifndef __YALIBC_STRUCT_TIMEVAL
#define __YALIBC_STRUCT_TIMEVAL
struct timeval {
    time_t tv_sec;
    suseconds_t tv_usec;
};
#endif

/* An entry of the database. */
struct utmpx {
    char ut_user[32];     /* the user's login name */
    char ut_id[4];        /* the initialization process's identifier */
    char ut_line[32];     /* the device's name */
    pid_t ut_pid;         /* the process */
    short ut_type;        /* the entry's type, below */
    struct timeval ut_tv; /* when the entry was made */
};

/* ut_type's values. */
#define EMPTY 0
#define BOOT_TIME 2
#define NEW_TIME 3
#define OLD_TIME 4
#define INIT_PROCESS 5
#define LOGIN_PROCESS 6
#define USER_PROCESS 7
#define DEAD_PROCESS 8

void endutxent(void);
struct utmpx *getutxent(void);
struct utmpx *getutxid(const struct utmpx *id);
struct utmpx *getutxline(const struct utmpx *line);
struct utmpx *pututxline(const struct utmpx *utmpx);
void setutxent(void);

#endif
