/* POSIX.1-2024's sys/types.h: every type the system interfaces share, each under the guard the other
   headers that define it use, so any of them may be included with this one in any order. A type's
   width is the same at either width of int unless it is int itself (blksize_t, pid_t). The pthread
   types are the one thread's: each object holds the state its functions keep, and an initializer of
   all zeros is each one's default. */
#ifndef _SYS_TYPES_H
#define _SYS_TYPES_H

#ifndef __YALIBC_SIZE_T
#define __YALIBC_SIZE_T
typedef @SIZE_TYPE@ size_t;
#endif

#ifndef __YALIBC_SSIZE_T
#define __YALIBC_SSIZE_T
typedef @PTRDIFF_TYPE@ ssize_t;
#endif

/* A file's blocks and preferred block size, as struct stat holds them (sys/stat.h). */
#ifndef __YALIBC_BLKCNT_T
#define __YALIBC_BLKCNT_T
typedef long blkcnt_t;
#endif

#ifndef __YALIBC_BLKSIZE_T
#define __YALIBC_BLKSIZE_T
typedef int blksize_t;
#endif

/* Processor time, the calendar time and a clock's name, as time.h has them. */
#ifndef __YALIBC_CLOCK_T
#define __YALIBC_CLOCK_T
typedef unsigned long clock_t;
#endif

#ifndef __YALIBC_TIME_T
#define __YALIBC_TIME_T
typedef long long time_t;
#endif

#ifndef __YALIBC_CLOCKID_T
#define __YALIBC_CLOCKID_T
typedef int clockid_t;
#endif

/* A file system's block and file counts (sys/statvfs.h): unsigned, as POSIX requires. */
#ifndef __YALIBC_FSBLKCNT_T
#define __YALIBC_FSBLKCNT_T
typedef unsigned long fsblkcnt_t;
#endif

#ifndef __YALIBC_FSFILCNT_T
#define __YALIBC_FSFILCNT_T
typedef unsigned long fsfilcnt_t;
#endif

/* A file's device, serial number, mode and links, and the ids of its owner and group. */
#ifndef __YALIBC_DEV_T
#define __YALIBC_DEV_T
typedef unsigned int dev_t;
#endif

#ifndef __YALIBC_INO_T
#define __YALIBC_INO_T
typedef unsigned long ino_t;
#endif

#ifndef __YALIBC_MODE_T
#define __YALIBC_MODE_T
typedef unsigned int mode_t;
#endif

#ifndef __YALIBC_NLINK_T
#define __YALIBC_NLINK_T
typedef unsigned int nlink_t;
#endif

#ifndef __YALIBC_UID_T
#define __YALIBC_UID_T
typedef unsigned int uid_t;
#endif

#ifndef __YALIBC_GID_T
#define __YALIBC_GID_T
typedef unsigned int gid_t;
#endif

/* An id of any kind: it holds every pid_t that names a process (all of them at least 0) and every
   uid_t and gid_t. */
#ifndef __YALIBC_ID_T
#define __YALIBC_ID_T
typedef unsigned int id_t;
#endif

/* An interprocess communication key, of the 32 bits ftok packs. */
#ifndef __YALIBC_KEY_T
#define __YALIBC_KEY_T
typedef long key_t;
#endif

/* A file offset: long, the type of fseek's offsets and of the port's _lseek. */
#ifndef __YALIBC_OFF_T
#define __YALIBC_OFF_T
typedef long off_t;
#endif

/* A process or process group id: signed, as POSIX requires. */
#ifndef __YALIBC_PID_T
#define __YALIBC_PID_T
typedef int pid_t;
#endif

/* A directory entry's length (dirent.h's posix_getdents): unsigned, as POSIX requires. */
#ifndef __YALIBC_RECLEN_T
#define __YALIBC_RECLEN_T
typedef unsigned int reclen_t;
#endif

/* Microseconds: signed, holding -1 through 1,000,000. */
#ifndef __YALIBC_SUSECONDS_T
#define __YALIBC_SUSECONDS_T
typedef long suseconds_t;
#endif

/* A timer's id, as timer_create gives it. */
#ifndef __YALIBC_TIMER_T
#define __YALIBC_TIMER_T
typedef int timer_t;
#endif

/* A thread's id; the one thread is 1. */
#ifndef __YALIBC_PTHREAD_T
#define __YALIBC_PTHREAD_T
typedef unsigned int pthread_t;
#endif

#ifndef __YALIBC_PTHREAD_KEY_T
#define __YALIBC_PTHREAD_KEY_T
typedef unsigned int pthread_key_t;
#endif

#ifndef __YALIBC_PTHREAD_ONCE_T
#define __YALIBC_PTHREAD_ONCE_T
typedef int pthread_once_t;
#endif

#ifndef __YALIBC_PTHREAD_SPINLOCK_T
#define __YALIBC_PTHREAD_SPINLOCK_T
typedef int pthread_spinlock_t;
#endif

/* A thread's attributes: its detach state, guard size, stack address and size, scheduling
   inheritance, policy and priority, and contention scope. */
#ifndef __YALIBC_PTHREAD_ATTR_T
#define __YALIBC_PTHREAD_ATTR_T
typedef struct {
    int __detach;
    size_t __guard;
    void *__stackaddr;
    size_t __stacksize;
    int __inherit;
    int __policy;
    int __priority;
    int __scope;
} pthread_attr_t;
#endif

/* A mutex: its type, robustness, protocol and priority ceiling, the times its owner holds it and its
   owner (0 when unlocked). */
#ifndef __YALIBC_PTHREAD_MUTEX_T
#define __YALIBC_PTHREAD_MUTEX_T
typedef struct {
    int __type;
    int __robust;
    int __protocol;
    int __ceiling;
    unsigned int __count;
    pthread_t __owner;
} pthread_mutex_t;
#endif

#ifndef __YALIBC_PTHREAD_MUTEXATTR_T
#define __YALIBC_PTHREAD_MUTEXATTR_T
typedef struct {
    int __type;
    int __robust;
    int __protocol;
    int __ceiling;
    int __pshared;
} pthread_mutexattr_t;
#endif

/* A condition variable, and its attributes: the clock its timed waits read, and whether it is shared
   between processes. */
#ifndef __YALIBC_PTHREAD_COND_T
#define __YALIBC_PTHREAD_COND_T
typedef struct {
    clockid_t __clock;
} pthread_cond_t;
#endif

#ifndef __YALIBC_PTHREAD_CONDATTR_T
#define __YALIBC_PTHREAD_CONDATTR_T
typedef struct {
    clockid_t __clock;
    int __pshared;
} pthread_condattr_t;
#endif

/* A read-write lock: the read locks held and whether the write lock is. */
#ifndef __YALIBC_PTHREAD_RWLOCK_T
#define __YALIBC_PTHREAD_RWLOCK_T
typedef struct {
    unsigned int __readers;
    int __writer;
} pthread_rwlock_t;
#endif

#ifndef __YALIBC_PTHREAD_RWLOCKATTR_T
#define __YALIBC_PTHREAD_RWLOCKATTR_T
typedef struct {
    int __pshared;
} pthread_rwlockattr_t;
#endif

/* A barrier: the threads it waits for and those waiting. */
#ifndef __YALIBC_PTHREAD_BARRIER_T
#define __YALIBC_PTHREAD_BARRIER_T
typedef struct {
    unsigned int __count;
    unsigned int __waiting;
} pthread_barrier_t;
#endif

#ifndef __YALIBC_PTHREAD_BARRIERATTR_T
#define __YALIBC_PTHREAD_BARRIERATTR_T
typedef struct {
    int __pshared;
} pthread_barrierattr_t;
#endif

#endif
