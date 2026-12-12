// XSI interprocess communication with one process (POSIX.1-2024 msgget, semget, shmget and the
// rest): nothing can be made, so msgget, semget and shmget answer -1 with ENOSYS (38) whatever the
// key and flags; no number is then an identifier, so msgctl, msgsnd, msgrcv, semctl (with and
// without its fourth argument), semop, shmctl and shmdt answer -1 with EINVAL (22), and shmat
// SHM_FAILED, which is (void *)-1, with EINVAL. Each pair: the answer, errno (0 before the call).
#include <sys/shm.h>
#include <sys/msg.h>
#include <sys/sem.h>
#include <errno.h>
#include "test.h"
#include "fd_prelude.h"
#define E(x) (errno = 0, pd((int16_t)(x)), pd(errno))
int main(void) {
    struct msqid_ds mq;
    struct semid_ds sm;
    struct shmid_ds sh;
    struct sembuf op = {0, 1, 0};
    char buf[8];

    E(msgget(IPC_PRIVATE, IPC_CREAT | 0600)); E(semget(IPC_PRIVATE, 1, IPC_CREAT | 0600)); E(shmget(IPC_PRIVATE, 256, IPC_CREAT | 0600)); eol();
    E(msgget(1234, 0)); E(semget(1234, 0, IPC_EXCL)); E(shmget(1234, 0, 0)); eol();
    E(msgctl(0, IPC_STAT, &mq)); E(msgctl(0, IPC_RMID, NULL)); E(msgsnd(0, buf, 4, IPC_NOWAIT)); E(msgrcv(0, buf, 4, 0, IPC_NOWAIT | MSG_NOERROR)); eol();
    E(semctl(0, 0, IPC_STAT, &sm)); E(semctl(0, 0, GETVAL)); E(semctl(-1, 0, IPC_RMID)); E(semop(0, &op, 1)); eol();
    E(shmctl(0, IPC_STAT, &sh)); E(shmctl(-1, IPC_RMID, NULL)); E(shmdt(buf)); eol();
    errno = 0; pd(shmat(0, NULL, 0) == SHM_FAILED); pd(errno);
    errno = 0; pd(shmat(0, buf, SHM_RND | SHM_RDONLY) == (void *)-1); pd(errno); eol();
    return 0;
}
