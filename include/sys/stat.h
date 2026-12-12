/* POSIX.1-2024's sys/stat.h, the part a port's system stubs serve (docs/libc.md § File status): a
   file's status, struct stat, as fstat, stat and lstat give it, the file types of a mode with Linux's
   values and their tests, and the permission bits, spelled as fcntl.h spells them so the two headers
   can be included together. time.h comes with it, for struct timespec and time_t, as POSIX allows.
   chmod, fchmod, mkdir, mkfifo, mknod, futimens, utimensat and their *at forms are declared and fail
   with ENOSYS, no stub serving them; fstatat is stat or lstat by a directory descriptor. */
#ifndef _SYS_STAT_H
#define _SYS_STAT_H

#include <time.h>

/* The types of a file's status. off_t is long, as unistd.h and fcntl.h have it; mode_t as fcntl.h has
   it. */
#ifndef __YALIBC_DEV_T
#define __YALIBC_DEV_T
typedef unsigned int dev_t;
#endif

#ifndef __YALIBC_INO_T
#define __YALIBC_INO_T
typedef unsigned long ino_t;
#endif

#ifndef __YALIBC_MODE_T
#define __YALIBC_MODE_T
typedef unsigned int mode_t;
#endif

#ifndef __YALIBC_NLINK_T
#define __YALIBC_NLINK_T
typedef unsigned int nlink_t;
#endif

#ifndef __YALIBC_UID_T
#define __YALIBC_UID_T
typedef unsigned int uid_t;
#endif

#ifndef __YALIBC_GID_T
#define __YALIBC_GID_T
typedef unsigned int gid_t;
#endif

#ifndef __YALIBC_OFF_T
#define __YALIBC_OFF_T
typedef long off_t;
#endif

#ifndef __YALIBC_BLKSIZE_T
#define __YALIBC_BLKSIZE_T
typedef int blksize_t;
#endif

#ifndef __YALIBC_BLKCNT_T
#define __YALIBC_BLKCNT_T
typedef long blkcnt_t;
#endif

/* A file's status: the device and file serial number that name it, its type and permissions, its
   links, owner and group, the device it is (a device's), its bytes, the times it was last read,
   written and changed, its preferred block size for input and output, and the 512-byte blocks it
   holds. */
struct stat {
    dev_t st_dev;
    ino_t st_ino;
    mode_t st_mode;
    nlink_t st_nlink;
    uid_t st_uid;
    gid_t st_gid;
    dev_t st_rdev;
    off_t st_size;
    struct timespec st_atim;
    struct timespec st_mtim;
    struct timespec st_ctim;
    blksize_t st_blksize;
    blkcnt_t st_blocks;
};

/* The whole seconds of each time, by their older names. */
#define st_atime st_atim.tv_sec
#define st_mtime st_mtim.tv_sec
#define st_ctime st_ctim.tv_sec

/* A mode's type: S_IFMT its mask, then each type's value within it. */
#define S_IFMT 0170000
#define S_IFBLK 060000
#define S_IFCHR 020000
#define S_IFIFO 010000
#define S_IFREG 0100000
#define S_IFDIR 040000
#define S_IFLNK 0120000
#define S_IFSOCK 0140000

/* Whether a mode is of each type. */
#define S_ISBLK(m) (((m) & S_IFMT) == S_IFBLK)
#define S_ISCHR(m) (((m) & S_IFMT) == S_IFCHR)
#define S_ISDIR(m) (((m) & S_IFMT) == S_IFDIR)
#define S_ISFIFO(m) (((m) & S_IFMT) == S_IFIFO)
#define S_ISREG(m) (((m) & S_IFMT) == S_IFREG)
#define S_ISLNK(m) (((m) & S_IFMT) == S_IFLNK)
#define S_ISSOCK(m) (((m) & S_IFMT) == S_IFSOCK)

/* Whether a file is a message queue, a semaphore or a shared memory object: none is ever one. */
#define S_TYPEISMQ(buf) ((void)(buf), 0)
#define S_TYPEISSEM(buf) ((void)(buf), 0)
#define S_TYPEISSHM(buf) ((void)(buf), 0)

/* The permission bits: read, write and search for the owner, the group and others, as fcntl.h has
   them; then set-user-ID, set-group-ID and the sticky bit, which no file here is given. */
#define S_IRWXU 0700
#define S_IRUSR 0400
#define S_IWUSR 0200
#define S_IXUSR 0100
#define S_IRWXG 070
#define S_IRGRP 040
#define S_IWGRP 020
#define S_IXGRP 010
#define S_IRWXO 07
#define S_IROTH 04
#define S_IWOTH 02
#define S_IXOTH 01
#define S_ISUID 04000
#define S_ISGID 02000
#define S_ISVTX 01000

/* The tv_nsec values that tell futimens and utimensat to set a time to now, or to leave it: Linux's,
   neither a count of nanoseconds a time can hold. */
#define UTIME_NOW 1073741823L
#define UTIME_OMIT 1073741822L

int fstat(int fildes, struct stat *buf);
int stat(const char *restrict path, struct stat *restrict buf);
int lstat(const char *restrict path, struct stat *restrict buf);

/* fstatat is stat or lstat by a directory descriptor. The rest change a mode, make a directory, a FIFO
   or a special file, or set a file's times: no stub does, and each answers -1 with errno ENOSYS until
   a port supplies its own (docs/libc.md § Paths). */
int fstatat(int fd, const char *restrict path, struct stat *restrict buf, int flag);
int chmod(const char *path, mode_t mode);
int fchmod(int fildes, mode_t mode);
int fchmodat(int fd, const char *path, mode_t mode, int flag);
int mkdir(const char *path, mode_t mode);
int mkdirat(int fd, const char *path, mode_t mode);
int mkfifo(const char *path, mode_t mode);
int mkfifoat(int fd, const char *path, mode_t mode);
int mknod(const char *path, mode_t mode, dev_t dev);
int mknodat(int fd, const char *path, mode_t mode, dev_t dev);
int utimensat(int fd, const char *path, const struct timespec times[2], int flag);
int futimens(int fildes, const struct timespec times[2]);

/* The file mode creation mask, which the library keeps itself: open and creat take its bits off the
   mode of a file they create (docs/libc.md § Descriptors). */
mode_t umask(mode_t cmask);

#endif
