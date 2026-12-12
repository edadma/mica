/* POSIX.1-2024's sys/ipc.h (README.md § Memory, IPC and asynchronous I/O): what the XSI
   interprocess communication headers share — the permissions of a queue, a semaphore set or a
   segment, the flags and commands, and ftok, which makes a key of a file and a number. The values are
   Linux's. No such object exists with one process: sys/msg.h, sys/sem.h and sys/shm.h say how each
   function fails. */
#ifndef _SYS_IPC_H
#define _SYS_IPC_H

#include <sys/types.h>

/* Who owns an object and who made it, and its read and write permission bits. */
struct ipc_perm {
    uid_t uid;
    gid_t gid;
    uid_t cuid;
    gid_t cgid;
    mode_t mode;
};

/* The flags of msgget, semget and shmget, beside the permission bits. */
#define IPC_CREAT 01000
#define IPC_EXCL 02000
#define IPC_NOWAIT 04000

/* The key of an object no other key reaches. */
#define IPC_PRIVATE ((key_t)0)

/* The commands of msgctl, semctl and shmctl. */
#define IPC_RMID 0
#define IPC_SET 1
#define IPC_STAT 2

key_t ftok(const char *path, int id);

#endif
