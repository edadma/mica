/* Threads (C11 §7.26, as C17 words it; docs/libc.md § Threads). yalibc runs one thread, the program's,
   and has no way to start another: thrd_create answers thrd_error, and every other function does
   what C asks of it where the calling thread is the only one there will ever be. A mutex is a type
   and a lock count, a condition variable has no waiter but its caller, and thread-specific storage
   is a table of __YALIBC_TSS_KEYS keys whose destructors thrd_exit runs. Each function is its own member of
   libc.b8a; a program that calls none links none of them. */
#ifndef _THREADS_H
#define _THREADS_H

#include <time.h>

/* The storage-class specifier of an object with thread storage duration (§7.26.1p3). With one thread,
   such an object is the one thread's alone, as a static one would be. */
#define thread_local _Thread_local

/* A once_flag that call_once has not yet run a function through. */
#define ONCE_FLAG_INIT { 0 }

/* How many rounds of destructors thrd_exit runs at most while values are left (§7.26.1p3). */
#define TSS_DTOR_ITERATIONS 4

/* How many keys of thread-specific storage may exist at once: tss_create refuses the next. */
#define __YALIBC_TSS_KEYS 8

/* A condition variable: nothing to record, there being no other thread to wait or signal. */
typedef unsigned char cnd_t;

/* A thread's identifier: thrd_current answers the one thread's, 1. */
typedef unsigned char thrd_t;

/* A key of thread-specific storage: an index into the table, from 0 to __YALIBC_TSS_KEYS - 1. */
typedef unsigned char tss_t;

/* A mutex: its type, as mtx_init was given it, and how many times its thread holds it locked. */
typedef struct {
    unsigned char __type;
    unsigned int __count;
} mtx_t;

typedef void (*tss_dtor_t)(void *);
typedef int (*thrd_start_t)(void *);

/* Whether call_once has run a function through the flag. */
typedef struct {
    unsigned char __done;
} once_flag;

/* A mutex's type: mtx_plain or mtx_timed, either with mtx_recursive or not. */
enum {
    mtx_plain = 0,
    mtx_recursive = 1,
    mtx_timed = 2
};

/* What the functions answer. */
enum {
    thrd_success = 0,
    thrd_busy = 1,
    thrd_error = 2,
    thrd_nomem = 3,
    thrd_timedout = 4
};

void call_once(once_flag *flag, void (*func)(void));

int cnd_broadcast(cnd_t *cond);
void cnd_destroy(cnd_t *cond);
int cnd_init(cnd_t *cond);
int cnd_signal(cnd_t *cond);
int cnd_timedwait(cnd_t *restrict cond, mtx_t *restrict mtx, const struct timespec *restrict ts);
int cnd_wait(cnd_t *cond, mtx_t *mtx);

void mtx_destroy(mtx_t *mtx);
int mtx_init(mtx_t *mtx, int type);
int mtx_lock(mtx_t *mtx);
int mtx_timedlock(mtx_t *restrict mtx, const struct timespec *restrict ts);
int mtx_trylock(mtx_t *mtx);
int mtx_unlock(mtx_t *mtx);

int thrd_create(thrd_t *thr, thrd_start_t func, void *arg);
thrd_t thrd_current(void);
int thrd_detach(thrd_t thr);
int thrd_equal(thrd_t thr0, thrd_t thr1);
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Noreturn
#endif
void thrd_exit(int res);
int thrd_join(thrd_t thr, int *res);
int thrd_sleep(const struct timespec *duration, struct timespec *remaining);
void thrd_yield(void);

int tss_create(tss_t *key, tss_dtor_t dtor);
void tss_delete(tss_t key);
void *tss_get(tss_t key);
int tss_set(tss_t key, void *val);

#endif
