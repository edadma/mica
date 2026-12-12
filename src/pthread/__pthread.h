/* What pthread.h's members share: the one thread's cancelability, its
   stack of cleanup handlers, the table of thread-specific data and pthread_exit's hook into it, and
   the wait of a lock that cannot come. */
#ifndef __YALIBC_PTHREAD_H
#define __YALIBC_PTHREAD_H

#include <pthread.h>
#include <limits.h>

/* The one thread's id. */
#define __YALIBC_THREAD ((pthread_t)1)

/* The priorities a priority ceiling may take: SCHED_FIFO's. */
#define __YALIBC_PRIO_MIN 1
#define __YALIBC_PRIO_MAX 32

/* The thread's cancelability state and type, and whether a cancellation request is pending. */
struct __yalibc_pthread_cancel_state {
    unsigned char state;
    unsigned char type;
    unsigned char pending;
};

extern struct __yalibc_pthread_cancel_state __yalibc_pthread_cancel;

/* The innermost cleanup handler pushed and not popped, or null. */
extern struct __yalibc_pthread_cleanup *__yalibc_pthread_cleanups;

/* Thread-specific data: each key's value and destructor, and a bit for each key that exists. A key
   that does not exist has a null value. */
struct __yalibc_pthread_key_table {
    void *values[PTHREAD_KEYS_MAX];
    void (*dtors[PTHREAD_KEYS_MAX])(void *);
    unsigned char used[(PTHREAD_KEYS_MAX + 7) / 8];
};

extern struct __yalibc_pthread_key_table __yalibc_pthread_keys;

/* Runs the destructors of thread-specific data; null until pthread_key_create makes a key. */
extern void (*__yalibc_pthread_key_hook)(void);

/* The wait for a lock no other thread can release, until clock_id reads *abstime: answers
   ETIMEDOUT once it does (at once for a time passed), or EINVAL, after no wait, for a clock neither
   CLOCK_REALTIME nor CLOCK_MONOTONIC or a tv_nsec outside [0, 1e9). */
int __yalibc_pthread_wait(clockid_t clock_id, const struct timespec *abstime);

/* The level pthread_setconcurrency last set, 0 until it does. */
extern int __yalibc_pthread_concurrency;

#endif
