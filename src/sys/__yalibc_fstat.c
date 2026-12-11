/* __yalibc_fstat: the status of the file open at fd, the core's member of a port hook (docs/libc.md
   § File status, § Porting): writes *st and answers 0, or answers an error number with *st untouched;
   errno is its own to change, fstat restoring it. A port whose system knows its files' status supplies
   its own member of this name, which then takes this one's place.

   This one learns what the stubs can tell. An fd past the stubs' word is EBADF. A terminal (_isatty 1)
   is a character device, mode 020620 (crw--w----, a terminal's on Linux), of 0 bytes. Anything else
   is asked its offset (_lseek SEEK_CUR): one that cannot seek (ESPIPE) is a pipe, mode 010600
   (prw-------), of 0 bytes; one that answers is a regular file, mode 0100644 (rw-r--r--), its size the
   offset of its end (_lseek SEEK_END), then the offset is set back where it was, so it is unchanged
   (a failure moving it back answers its error, leaving it at the end); any other failure, EBADF for an
   fd not open, is answered, nothing moved. Of what the stubs cannot know: st_dev, st_ino, st_uid,
   st_gid and st_rdev 0, st_nlink 1, every time 0 s 0 ns (the Epoch); st_blksize 512 and st_blocks the
   512-byte blocks the size fills, the last counted part-filled. */
#include <errno.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "__port.h"

int __yalibc_fstat(int fd, struct stat *st)
{
    long here, size = 0;
    mode_t mode;

    if (fd != (__YALIBC_SYS_INT)fd)
        return EBADF;
    if (_isatty(fd)) {
        mode = S_IFCHR | S_IRUSR | S_IWUSR | S_IWGRP;
    } else if ((here = _lseek(fd, 0, SEEK_CUR)) == -1) {
        if (errno != ESPIPE)
            return errno;
        mode = S_IFIFO | S_IRUSR | S_IWUSR;
    } else {
        mode = S_IFREG | S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH;
        if ((size = _lseek(fd, 0, SEEK_END)) == -1 || _lseek(fd, here, SEEK_SET) == -1)
            return errno;
    }
    memset(st, 0, sizeof *st);
    st->st_mode = mode;
    st->st_nlink = 1;
    st->st_size = size;
    st->st_blksize = 512;
    st->st_blocks = (size >> 9) + ((size & 511) != 0);
    return 0;
}
