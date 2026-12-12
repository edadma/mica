/* POSIX.1-2024's dirent.h (docs/libc.md § Directories): a directory stream and its entries. One
   function reads a directory, posix_getdents, and it is the port's to supply: the core's answers that
   no descriptor is a directory's. Everything else here is C over it and over open, fstat, lseek and
   close, so a port whose posix_getdents reads (and whose open takes O_DIRECTORY) has all of it. Each
   function is its own member of the library. */
#ifndef _DIRENT_H
#define _DIRENT_H

#ifndef __YALIBC_SIZE_T
#define __YALIBC_SIZE_T
typedef @SIZE_TYPE@ size_t;
#endif

#ifndef __YALIBC_SSIZE_T
#define __YALIBC_SSIZE_T
typedef @PTRDIFF_TYPE@ ssize_t;
#endif

#ifndef __YALIBC_INO_T
#define __YALIBC_INO_T
typedef unsigned long ino_t;
#endif

#ifndef __YALIBC_RECLEN_T
#define __YALIBC_RECLEN_T
typedef unsigned int reclen_t;
#endif

/* A directory stream: what opendir and fdopendir answer and closedir frees. */
typedef struct __yalibc_dir DIR;

/* An entry as readdir answers it: the file's serial number and its name, of at most NAME_MAX (255)
   characters and a NUL. scandir's entries are allocated to their names' lengths, so d_name's size is
   not an entry's. */
struct dirent {
    ino_t d_ino;
    char d_name[256];
};

/* An entry as posix_getdents writes it: the serial number, the bytes from this entry to the next,
   the file's type (a DT_ value) and the name with its NUL. */
struct posix_dent {
    ino_t d_ino;
    reclen_t d_reclen;
    unsigned char d_type;
    char d_name[];
};

/* A file's type in d_type, Linux's values. No message queue, semaphore, shared memory object or
   typed memory object is a file of its own type, so DT_MQ, DT_SEM, DT_SHM and DT_TMO are never
   answered. */
#define DT_UNKNOWN 0
#define DT_FIFO 1
#define DT_CHR 2
#define DT_DIR 4
#define DT_BLK 6
#define DT_REG 8
#define DT_LNK 10
#define DT_SOCK 12
#define DT_MQ 13
#define DT_SEM 14
#define DT_SHM 15
#define DT_TMO 16

int alphasort(const struct dirent **a, const struct dirent **b);
int closedir(DIR *dirp);
int dirfd(DIR *dirp);
DIR *fdopendir(int fd);
DIR *opendir(const char *dirname);
ssize_t posix_getdents(int fildes, void *buf, size_t nbyte, int flags);
struct dirent *readdir(DIR *dirp);
int readdir_r(DIR *restrict dirp, struct dirent *restrict entry, struct dirent **restrict result);
void rewinddir(DIR *dirp);
int scandir(const char *dir, struct dirent ***namelist, int (*sel)(const struct dirent *),
            int (*compar)(const struct dirent **, const struct dirent **));
void seekdir(DIR *dirp, long loc);
long telldir(DIR *dirp);

#endif
