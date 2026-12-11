// fcntl.h's POSIX.1-2024 constants and types (values only; what open does with them is its own):
// the access modes, O_EXEC and O_SEARCH sharing the one value POSIX lets them share, all within
// O_ACCMODE; the creation and status flags, each a bit of its own outside O_ACCMODE (their OR has as
// many bits as there are flags), O_TTY_INIT 0; the fcntl commands, seventeen distinct values; FD_CLOEXEC
// and FD_CLOFORK distinct bits; the lock types distinct; the owner types; AT_FDCWD negative and the AT_
// flags distinct bits; the six advice values distinct; the set-ID and sticky bits; struct flock's and
// struct f_owner_ex's members. A line per group.
#include <fcntl.h>
#include <stdio.h>
static int bits(unsigned v) { int n = 0; while (v) { n += v & 1; v >>= 1; } return n; }
static int distinct(const int *v, int n) { int i, j, s = 0; for (i = 0; i < n; i++) for (j = i + 1; j < n; j++) s += v[i] == v[j]; return s == 0; }
int main(void) {
    unsigned fl[] = {O_CREAT, O_TRUNC, O_APPEND, O_EXCL, O_CLOEXEC, O_CLOFORK, O_DIRECTORY, O_NOCTTY, O_NOFOLLOW,
                     O_NONBLOCK, O_SYNC, O_DSYNC, O_RSYNC};
    int cmd[] = {F_DUPFD, F_DUPFD_CLOEXEC, F_DUPFD_CLOFORK, F_GETFD, F_SETFD, F_GETFL, F_SETFL, F_GETLK, F_SETLK,
                 F_SETLKW, F_OFD_GETLK, F_OFD_SETLK, F_OFD_SETLKW, F_GETOWN, F_GETOWN_EX, F_SETOWN, F_SETOWN_EX};
    int lk[] = {F_RDLCK, F_UNLCK, F_WRLCK}, adv[] = {POSIX_FADV_DONTNEED, POSIX_FADV_NOREUSE, POSIX_FADV_NORMAL,
                POSIX_FADV_RANDOM, POSIX_FADV_SEQUENTIAL, POSIX_FADV_WILLNEED};
    unsigned all = 0; int i, outside = 1;
    struct flock l; struct f_owner_ex o;
    for (i = 0; i < 13; i++) { all |= fl[i]; outside &= (fl[i] & O_ACCMODE) == 0 && bits(fl[i]) == 1; }
    printf("%d %d %d %d %d %d %d\n", O_RDONLY, O_WRONLY, O_RDWR, O_EXEC, O_SEARCH, O_ACCMODE,
           (O_EXEC & O_ACCMODE) == O_EXEC);
    printf("%d %d %d %d\n", bits(all), outside, O_TTY_INIT, bits(O_CLOEXEC | O_CLOFORK | O_DIRECTORY | O_NOCTTY | O_NOFOLLOW));
    printf("%d %d %d %d %d\n", distinct(cmd, 17), FD_CLOEXEC, FD_CLOFORK, bits(FD_CLOEXEC | FD_CLOFORK), distinct(lk, 3));
    printf("%d %d %d\n", F_OWNER_PID, F_OWNER_PGRP, F_OWNER_PID != F_OWNER_PGRP);
    printf("%d %d %d\n", AT_FDCWD < 0, bits(AT_EACCESS | AT_SYMLINK_NOFOLLOW | AT_SYMLINK_FOLLOW | AT_REMOVEDIR), distinct(adv, 6));
    printf("%o %o %o\n", S_ISUID, S_ISGID, S_ISVTX);
    l.l_type = F_WRLCK; l.l_whence = SEEK_SET; l.l_start = 70000L; l.l_len = 0; l.l_pid = 1;
    o.type = F_OWNER_PID; o.pid = 1;
    printf("%d %d %ld %ld %d %d %d\n", l.l_type, l.l_whence, (long)l.l_start, (long)l.l_len, (int)l.l_pid, o.type, (int)o.pid);
    return 0;
}
