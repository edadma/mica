/* POSIX.1-2024's sys/statvfs.h (docs/libc.md § Paths): a file system's status, struct statvfs, and
   the two functions that would give it. No stub tells anything of a file system, so statvfs and
   fstatvfs answer -1 with errno ENOSYS until a port supplies its own. */
#ifndef _SYS_STATVFS_H
#define _SYS_STATVFS_H

#ifndef __YALIBC_FSBLKCNT_T
#define __YALIBC_FSBLKCNT_T
typedef unsigned long fsblkcnt_t;
#endif

#ifndef __YALIBC_FSFILCNT_T
#define __YALIBC_FSFILCNT_T
typedef unsigned long fsfilcnt_t;
#endif

struct statvfs {
    unsigned long f_bsize;   /* the file system's block size */
    unsigned long f_frsize;  /* the fundamental block size, the unit of the three counts below */
    fsblkcnt_t f_blocks;     /* blocks on the file system */
    fsblkcnt_t f_bfree;      /* free blocks */
    fsblkcnt_t f_bavail;     /* free blocks a process without privileges may take */
    fsfilcnt_t f_files;      /* file serial numbers */
    fsfilcnt_t f_ffree;      /* free file serial numbers */
    fsfilcnt_t f_favail;     /* free file serial numbers a process without privileges may take */
    unsigned long f_fsid;    /* the file system's ID */
    unsigned long f_flag;    /* ST_RDONLY, ST_NOSUID */
    unsigned long f_namemax; /* the longest filename */
};

/* f_flag's bits: a read-only file system, and one that ignores the set-user-ID and set-group-ID
   bits. Linux's values. */
#define ST_RDONLY 1
#define ST_NOSUID 2

int statvfs(const char *restrict path, struct statvfs *restrict buf);
int fstatvfs(int fildes, struct statvfs *buf);

#endif
