/* posix_getdents: the next entries of the directory open at fildes, written at buf as struct
   posix_dent, as many as nbyte bytes hold (POSIX.1-2024 posix_getdents, docs/libc.md § Directories).
   It is the port's hook for the whole of dirent.h, glob, nftw and wordexp's patterns: a port whose
   system has directories supplies its own member of this name, answering the bytes written, 0 at the
   end of the directory, or -1 with errno set, and starting again from the first entry after
   lseek(fildes, 0, SEEK_SET).

   This one is the core's: no descriptor the stubs give is a directory's, so it answers -1 with errno
   ENOTDIR for one that is open, and with fstat's error, EBADF, for one that is not. Nothing is
   written. */
#include <dirent.h>
#include <errno.h>
#include <sys/stat.h>

ssize_t posix_getdents(int fildes, void *buf, size_t nbyte, int flags)
{
    struct stat st;

    (void)buf;
    (void)nbyte;
    (void)flags;
    if (fstat(fildes, &st) == 0)
        errno = ENOTDIR;
    return -1;
}
