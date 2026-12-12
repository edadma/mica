/* POSIX.1-2024's sys/mman.h (README.md § Memory, IPC and asynchronous I/O): memory mapping in a
   library with no system behind it. mmap gives anonymous private memory from the heap, whole pages
   of sysconf(_SC_PAGESIZE) bytes, zeroed, and refuses a file's; munmap gives a whole mapping back;
   mprotect, msync and the locking functions answer for memory that is always readable, writable and
   resident. No shared memory object exists: shm_open fails with ENOSYS and shm_unlink with ENOENT.
   The typed memory functions are not declared (_POSIX_TYPED_MEMORY_OBJECTS is -1). The values are
   Linux's. */
#ifndef _SYS_MMAN_H
#define _SYS_MMAN_H

#include <sys/types.h>

/* The accesses a mapping allows. */
#define PROT_NONE 0
#define PROT_READ 1
#define PROT_WRITE 2
#define PROT_EXEC 4

/* mmap's flags. */
#define MAP_SHARED 0x01
#define MAP_PRIVATE 0x02
#define MAP_FIXED 0x10
#define MAP_ANONYMOUS 0x20
#define MAP_ANON MAP_ANONYMOUS

/* msync's flags. */
#define MS_ASYNC 1
#define MS_INVALIDATE 2
#define MS_SYNC 4

/* mlockall's flags. */
#define MCL_CURRENT 1
#define MCL_FUTURE 2

/* What mmap answers when it fails. */
#define MAP_FAILED ((void *)-1)

/* posix_madvise's advice. */
#define POSIX_MADV_NORMAL 0
#define POSIX_MADV_RANDOM 1
#define POSIX_MADV_SEQUENTIAL 2
#define POSIX_MADV_WILLNEED 3
#define POSIX_MADV_DONTNEED 4

int mlock(const void *addr, size_t len);
int mlockall(int flags);
void *mmap(void *addr, size_t len, int prot, int flags, int fildes, off_t off);
int mprotect(void *addr, size_t len, int prot);
int msync(void *addr, size_t len, int flags);
int munlock(const void *addr, size_t len);
int munlockall(void);
int munmap(void *addr, size_t len);
int posix_madvise(void *addr, size_t len, int advice);
int shm_open(const char *name, int oflag, mode_t mode);
int shm_unlink(const char *name);

#endif
