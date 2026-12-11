/* POSIX.1-2024's fcntl.h, the part the Bitty8 port's stubs serve (docs/libc.md § Descriptors): open
   and creat over the _open stub, the open flags it honours with its values, and the permission bits of
   a file's mode. The O_ flags are spelled as sys/b8stubs.h spells them, so the two headers can be
   included together. A flag _open has no bit for (O_CLOEXEC, O_NONBLOCK, O_NOCTTY, O_SYNC, …) and
   fcntl itself with its F_ commands are not defined, rather than accepted and ignored. */
#ifndef _FCNTL_H
#define _FCNTL_H

/* A file's mode, the permission bits open and creat give a file they create. */
#ifndef __YALIBC_MODE_T
#define __YALIBC_MODE_T
typedef unsigned int mode_t;
#endif

/* A file offset, as unistd.h has it. */
#ifndef __YALIBC_OFF_T
#define __YALIBC_OFF_T
typedef long off_t;
#endif

/* The access modes, O_ACCMODE their mask, then the flags open may add to one. */
#define O_RDONLY 0
#define O_WRONLY 1
#define O_RDWR 2
#define O_ACCMODE 3
#define O_CREAT 0x0004
#define O_TRUNC 0x0008
#define O_APPEND 0x0010
#define O_EXCL 0x0020

/* lseek's whence, as stdio.h and unistd.h have them. */
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2

/* The permission bits of a mode: read, write and search for the owner, the group and others. The
   open service gives a file it creates these (mode & 0777), narrowed by the host's umask; the set-ID
   and sticky bits, which it does not give, are not defined. */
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

int open(const char *path, int oflag, ...);
int creat(const char *path, mode_t mode);

#endif
