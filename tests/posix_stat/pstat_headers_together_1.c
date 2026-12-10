// sys/stat.h, then fcntl.h, unistd.h and time.h, compile together: their mode_t, off_t and permission
// bits agree. Each line: the bytes of dev_t, ino_t, mode_t, nlink_t, uid_t, gid_t, off_t, blksize_t,
// blkcnt_t, time_t and struct stat (an unsigned int each but ino_t, off_t and blkcnt_t, long, and
// time_t, long long); which types are unsigned (the first six) and signed (the last three); the file
// types in octal, Linux's values; the permission bits; then, for each type with every other bit of a
// mode set, S_ISBLK, S_ISCHR, S_ISFIFO, S_ISREG, S_ISDIR, S_ISLNK and S_ISSOCK, and for a mode of 0 and
// for S_IFMT itself, a type of none; S_TYPEISMQ, S_TYPEISSEM and S_TYPEISSHM, never; st_atime,
// st_mtime and st_ctime, the seconds of st_atim, st_mtim and st_ctim; and a name of each other header.
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>
#include "test.h"
#include "tm_prelude.h"
#include "fd_prelude.h"
#include "stat_prelude.h"
static void is(mode_t m) { pd(S_ISBLK(m)); pd(S_ISCHR(m)); pd(S_ISFIFO(m)); pd(S_ISREG(m)); pd(S_ISDIR(m)); pd(S_ISLNK(m)); pd(S_ISSOCK(m)); eol(); }
int main(void) {
    static const mode_t types[] = { S_IFBLK, S_IFCHR, S_IFIFO, S_IFREG, S_IFDIR, S_IFLNK, S_IFSOCK };
    struct stat s;
    int i;
    pu(sizeof(dev_t)); pu(sizeof(ino_t)); pu(sizeof(mode_t)); pu(sizeof(nlink_t)); pu(sizeof(uid_t)); pu(sizeof(gid_t));
    pu(sizeof(off_t)); pu(sizeof(blksize_t)); pu(sizeof(blkcnt_t)); pu(sizeof(time_t)); pu(sizeof(struct stat)); eol();
    pd((dev_t)-1 > 0); pd((ino_t)-1 > 0); pd((mode_t)-1 > 0); pd((nlink_t)-1 > 0); pd((uid_t)-1 > 0); pd((gid_t)-1 > 0);
    pd((off_t)-1 < 0); pd((blksize_t)-1 < 0); pd((blkcnt_t)-1 < 0); eol();
    po(S_IFMT); po(S_IFBLK); po(S_IFCHR); po(S_IFIFO); po(S_IFREG); po(S_IFDIR); po(S_IFLNK); po(S_IFSOCK); eol();
    po(S_IRWXU); po(S_IRUSR); po(S_IWUSR); po(S_IXUSR); po(S_IRWXG); po(S_IRGRP); po(S_IWGRP); po(S_IXGRP);
    po(S_IRWXO); po(S_IROTH); po(S_IWOTH); po(S_IXOTH); po(S_ISUID); po(S_ISGID); po(S_ISVTX); eol();
    for (i = 0; i < 7; i++) is(types[i] | 07777);
    is(0); is(S_IFMT);
    pd(S_TYPEISMQ(&s)); pd(S_TYPEISSEM(&s)); pd(S_TYPEISSHM(&s)); eol();
    s.st_atim.tv_sec = 1; s.st_mtim.tv_sec = 2; s.st_ctim.tv_sec = 3;
    pll(s.st_atime); pll(s.st_mtime); pll(s.st_ctime);
    s.st_mtime = 9; pll(s.st_mtim.tv_sec); eol();
    pd(O_RDONLY); pd(SEEK_END); pd(STDERR_FILENO); pd(CLOCK_MONOTONIC); eol();
    return 0;
}
