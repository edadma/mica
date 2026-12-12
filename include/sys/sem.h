/* POSIX.1-2024's sys/sem.h (README.md § Memory, IPC and asynchronous I/O): XSI semaphore sets,
   with all of sys/ipc.h. No set can be made — semget answers -1 with errno ENOSYS — so no number is
   a set's identifier: semctl and semop answer -1 with EINVAL. */
#ifndef _SYS_SEM_H
#define _SYS_SEM_H

#include <sys/ipc.h>

/* semop's flag: the operation is undone when the process ends. */
#define SEM_UNDO 010000

/* semctl's commands, beside sys/ipc.h's. */
#define GETPID 11
#define GETVAL 12
#define GETALL 13
#define GETNCNT 14
#define GETZCNT 15
#define SETVAL 16
#define SETALL 17

/* A set's status. */
struct semid_ds {
    struct ipc_perm sem_perm;
    unsigned short sem_nsems;
    time_t sem_otime;
    time_t sem_ctime;
};

/* One operation of semop: on which semaphore, by how much, and how. */
struct sembuf {
    unsigned short sem_num;
    short sem_op;
    short sem_flg;
};

int semctl(int semid, int semnum, int cmd, ...);
int semget(key_t key, int nsems, int semflg);
int semop(int semid, struct sembuf *sops, size_t nsops);

#endif
