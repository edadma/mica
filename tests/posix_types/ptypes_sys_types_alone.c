// sys/types.h compiles alone, before any other header, and defines every type POSIX.1-2024 names in it.
// Line 1: the bytes of blkcnt_t, blksize_t, clock_t, clockid_t, dev_t, fsblkcnt_t, fsfilcnt_t, gid_t,
// id_t, ino_t, key_t, mode_t, nlink_t, off_t, pid_t, reclen_t, size_t, ssize_t, suseconds_t, time_t,
// timer_t, uid_t (int's width shows in blksize_t, clockid_t, the unsigned ints, pid_t and timer_t).
// Line 2: whether each is signed, in the same order — POSIX requires blkcnt_t, blksize_t, off_t,
// pid_t, ssize_t and suseconds_t signed and fsblkcnt_t, fsfilcnt_t, reclen_t and size_t unsigned.
// Line 3: suseconds_t holds -1 and 1000000; time_t is at least 64 bits; id_t holds every uid_t and
// gid_t and every pid_t of a process (0 up). Line 4: the pthread types, each an object of its own.
#include <sys/types.h>
#include <stdio.h>
#define SG(t) ((t)-1 < 0)
int main(void) {
    suseconds_t us = 1000000;
    pthread_t th = 1; pthread_key_t k = 0; pthread_once_t o = 0; pthread_spinlock_t sp = 0;
    pthread_attr_t at = {0}; pthread_mutex_t mu = {0}; pthread_mutexattr_t ma = {0};
    pthread_cond_t cv = {0}; pthread_condattr_t ca = {0}; pthread_rwlock_t rw = {0};
    pthread_rwlockattr_t ra = {0}; pthread_barrier_t ba = {0}; pthread_barrierattr_t bb = {0};
    printf("%u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u\n",
           (unsigned)sizeof(blkcnt_t), (unsigned)sizeof(blksize_t), (unsigned)sizeof(clock_t),
           (unsigned)sizeof(clockid_t), (unsigned)sizeof(dev_t), (unsigned)sizeof(fsblkcnt_t),
           (unsigned)sizeof(fsfilcnt_t), (unsigned)sizeof(gid_t), (unsigned)sizeof(id_t), (unsigned)sizeof(ino_t),
           (unsigned)sizeof(key_t), (unsigned)sizeof(mode_t), (unsigned)sizeof(nlink_t), (unsigned)sizeof(off_t),
           (unsigned)sizeof(pid_t), (unsigned)sizeof(reclen_t), (unsigned)sizeof(size_t), (unsigned)sizeof(ssize_t),
           (unsigned)sizeof(suseconds_t), (unsigned)sizeof(time_t), (unsigned)sizeof(timer_t), (unsigned)sizeof(uid_t));
    printf("%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n",
           SG(blkcnt_t), SG(blksize_t), SG(clock_t), SG(clockid_t), SG(dev_t), SG(fsblkcnt_t), SG(fsfilcnt_t),
           SG(gid_t), SG(id_t), SG(ino_t), SG(key_t), SG(mode_t), SG(nlink_t), SG(off_t), SG(pid_t), SG(reclen_t),
           SG(size_t), SG(ssize_t), SG(suseconds_t), SG(time_t), SG(timer_t), SG(uid_t));
    printf("%d %d %d %d %d %d\n", (suseconds_t)-1 < 0, us == 1000000L, sizeof(time_t) * 8 >= 64,
           sizeof(id_t) >= sizeof(uid_t), sizeof(id_t) >= sizeof(gid_t), sizeof(id_t) >= sizeof(pid_t));
    printf("%u %u %d %d %d %d %d %d %d %d %d %d %d %d\n", th, k, o, sp, at.__detach, mu.__type, ma.__type,
           cv.__clock, ca.__pshared, rw.__writer, ra.__pshared, (int)ba.__count, bb.__pshared, (int)mu.__owner);
    return 0;
}
