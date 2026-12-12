/* POSIX.1-2024's sys/shm.h (README.md § Memory, IPC and asynchronous I/O): XSI shared memory, with
   all of sys/ipc.h. No segment can be made — shmget answers -1 with errno ENOSYS — so no number is
   a segment's identifier and no address a segment's: shmctl and shmdt answer -1 and shmat SHM_FAILED,
   each with EINVAL. */
#ifndef _SYS_SHM_H
#define _SYS_SHM_H

#include <sys/ipc.h>

/* stdint.h's intptr_t, which SHM_FAILED is spelled with. */
#ifndef __YALIBC_INTPTR_T
#define __YALIBC_INTPTR_T
typedef @INTPTR_TYPE@ intptr_t;
#endif

/* shmat's flags: attach for reading alone, and round the address down to a multiple of SHMLBA, a
   page (sysconf(_SC_PAGESIZE)). */
#define SHM_RDONLY 010000
#define SHM_RND 020000
#define SHMLBA 256

/* What shmat answers when it fails. */
#define SHM_FAILED ((void *)(intptr_t)-1)

/* How many attachments a segment has. */
typedef unsigned int shmatt_t;

/* A segment's status. */
struct shmid_ds {
    struct ipc_perm shm_perm;
    size_t shm_segsz;
    pid_t shm_lpid;
    pid_t shm_cpid;
    shmatt_t shm_nattch;
    time_t shm_atime;
    time_t shm_dtime;
    time_t shm_ctime;
};

void *shmat(int shmid, const void *shmaddr, int shmflg);
int shmctl(int shmid, int cmd, struct shmid_ds *buf);
int shmdt(const void *shmaddr);
int shmget(key_t key, size_t size, int shmflg);

#endif
