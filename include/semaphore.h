/* Semaphores (POSIX.1-2024 <semaphore.h>). A semaphore is its value, at most SEM_VALUE_MAX. yalibc
   runs one thread, so no other can post a semaphore whose value is 0: sem_wait on one answers EDEADLK
   rather than wait for ever, and a timed wait runs to its time and answers ETIMEDOUT. There is no
   name space for named semaphores: sem_open and sem_unlink answer ENOSYS. The functions set errno. */
#ifndef _SEMAPHORE_H
#define _SEMAPHORE_H

#include <sys/types.h>
#include <time.h>

typedef struct {
    unsigned int __value;
} sem_t;

/* What sem_open answers when it fails. */
#define SEM_FAILED ((sem_t *)0)

int sem_clockwait(sem_t *restrict sem, clockid_t clock_id, const struct timespec *restrict abstime);
int sem_close(sem_t *sem);
int sem_destroy(sem_t *sem);
int sem_getvalue(sem_t *restrict sem, int *restrict sval);
int sem_init(sem_t *sem, int pshared, unsigned value);
sem_t *sem_open(const char *name, int oflag, ...);
int sem_post(sem_t *sem);
int sem_timedwait(sem_t *restrict sem, const struct timespec *restrict abstime);
int sem_trywait(sem_t *sem);
int sem_unlink(const char *name);
int sem_wait(sem_t *sem);

#endif
