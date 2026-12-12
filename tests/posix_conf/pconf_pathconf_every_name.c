// pathconf of a file and fpathconf of it open answer every _PC_ name alike, errno left as it was (7)
// (POSIX.1-2024 fpathconf, README.md § Configuration): limits.h's limits, unistd.h's per-file
// options (-1 for none, 1 for every file), -1 for the transfer sizes and the allocation granule. Then
// the edges: a name of nothing (0, one past the last, -1) is -1 with EINVAL, even for a path that is
// not there or a descriptor that is not open, the name being checked first; a missing file is -1 with
// ENOENT, a missing one in a directory too, the empty path too; a descriptor not open is -1 with
// EBADF. Each line: the name, pathconf's answer, errno, fpathconf's answer, errno.
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
static int fd;
static void show(const char *s, int name) {
    long p, f; int pe, fe;
    errno = 7; p = pathconf("f", name); pe = errno;
    errno = 7; f = fpathconf(fd, name); fe = errno;
    printf("%s %ld %d %ld %d\n", s, p, pe, f, fe);
}
// _PC_FILESIZEBITS is the bits of off_t, whatever its width: each answer is that (1), and errno.
static void bits(void) {
    long p, f, want = 8 * (long)sizeof(off_t); int pe, fe;
    errno = 7; p = pathconf("f", _PC_FILESIZEBITS); pe = errno;
    errno = 7; f = fpathconf(fd, _PC_FILESIZEBITS); fe = errno;
    printf("_PC_FILESIZEBITS off_t's %d %d %d %d\n", p == want, pe, f == want, fe);
}
static void pc(const char *path, int name) { long v; errno = 7; v = pathconf(path, name); printf("%ld %d\n", v, errno); }
static void fpc(int d, int name) { long v; errno = 7; v = fpathconf(d, name); printf("%ld %d\n", v, errno); }
#define P(n) show(#n, n)
int main(void) {
    fd = open("f", O_RDONLY);
    P(_PC_2_SYMLINKS); P(_PC_ALLOC_SIZE_MIN); P(_PC_ASYNC_IO); P(_PC_CHOWN_RESTRICTED); P(_PC_FALLOC);
    bits(); P(_PC_LINK_MAX); P(_PC_MAX_CANON); P(_PC_MAX_INPUT); P(_PC_NAME_MAX); P(_PC_NO_TRUNC);
    P(_PC_PATH_MAX); P(_PC_PIPE_BUF); P(_PC_PRIO_IO); P(_PC_REC_INCR_XFER_SIZE); P(_PC_REC_MAX_XFER_SIZE);
    P(_PC_REC_MIN_XFER_SIZE); P(_PC_REC_XFER_ALIGN); P(_PC_SYMLINK_MAX); P(_PC_SYNC_IO); P(_PC_TEXTDOMAIN_MAX);
    P(_PC_TIMESTAMP_RESOLUTION); P(_PC_VDISABLE);
    pc("f", 0); pc("f", _PC_VDISABLE + 1); pc("f", -1); pc("missing", 0);
    fpc(fd, 0); fpc(fd, _PC_VDISABLE + 1); fpc(fd, -1); fpc(9, 0);
    pc("missing", _PC_NAME_MAX); pc("d/missing", _PC_NAME_MAX); pc("", _PC_NAME_MAX);
    fpc(9, _PC_NAME_MAX); fpc(-1, _PC_NAME_MAX);
    close(fd); fpc(fd, _PC_NAME_MAX);
    return 0;
}
