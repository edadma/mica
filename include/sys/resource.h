/* POSIX.1-2024's sys/resource.h (README.md § Porting): the resource limits, none of
   which is imposed or can be; the resources used, the processor time of the one process; and the
   nice value, which unistd.h's nice shares. */
#ifndef _SYS_RESOURCE_H
#define _SYS_RESOURCE_H

#ifndef __YALIBC_ID_T
#define __YALIBC_ID_T
typedef unsigned int id_t;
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

/* A limit's value. Every value is representable, so the two saved limits are no limit's own
   value. No limit is the type's greatest value, whatever long's width. */
typedef unsigned long rlim_t;

#define RLIM_INFINITY (~0UL)
#define RLIM_SAVED_MAX RLIM_INFINITY
#define RLIM_SAVED_CUR RLIM_INFINITY

struct rlimit {
    rlim_t rlim_cur;
    rlim_t rlim_max;
};

/* The resources: a core file's size, processor time, the data segment, a file's size, the open
   files, the stack and the address space. */
#define RLIMIT_CORE 0
#define RLIMIT_CPU 1
#define RLIMIT_DATA 2
#define RLIMIT_FSIZE 3
#define RLIMIT_NOFILE 4
#define RLIMIT_STACK 5
#define RLIMIT_AS 6

/* The time used in the program and in the system for it. */
struct rusage {
    struct timeval ru_utime;
    struct timeval ru_stime;
};

/* Whose resources getrusage answers: the process's, its ended children's. */
#define RUSAGE_SELF 0
#define RUSAGE_CHILDREN (-1)

/* Whose nice value: a process's, a process group's, a user's. */
#define PRIO_PROCESS 0
#define PRIO_PGRP 1
#define PRIO_USER 2

int getpriority(int which, id_t who);
int getrlimit(int resource, struct rlimit *rlp);
int getrusage(int who, struct rusage *r_usage);
int setpriority(int which, id_t who, int value);
int setrlimit(int resource, const struct rlimit *rlp);

#endif
