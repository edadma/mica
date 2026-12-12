/* opendir: a directory stream over the directory at dirname (POSIX.1-2024 opendir, docs/libc.md
   § Directories): the directory opened with open — O_RDONLY, O_DIRECTORY and O_CLOEXEC — and the
   descriptor handed to fdopendir. Answers the stream, or a null pointer with errno set by whichever
   failed, the descriptor closed again: open's error (ENOENT for a missing name, ENOTDIR for a file
   that is no directory), or fdopendir's. */
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

DIR *opendir(const char *dirname)
{
    int fd = open(dirname, O_RDONLY | O_DIRECTORY | O_CLOEXEC), e;
    DIR *d;

    if (fd == -1)
        return 0;
    if (!(d = fdopendir(fd))) {
        e = errno;
        close(fd);
        errno = e;
    }
    return d;
}
