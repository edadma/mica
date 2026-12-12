/* The host's services behind the host port's stubs. This file alone is compiled against the host's
   headers and linked into a dynamic library of its own, so each name it calls — write, open, getenv —
   binds to the host's C library and never to the yalibc member of the same name in the program; it
   includes no header of yalibc's and yalibc includes none of the host's.

   What a test controls reaches it through the environment the runner starts the program with:

     YALIBC_TEST_ROOT   the directory file paths are served beneath; unset, every path is EACCES
     YALIBC_TEST_TIME   the calendar time at the program's start, seconds since the Epoch; unset,
                        the host's at that moment
     YALIBC_TEST_TTYS   the standard streams that are terminals, of "stdin", "stdout" and "stderr"
                        separated by commas; unset, none
     YALIBC_TEST_HEAP   the bytes of the heap _sbrk hands out; unset, 1048576

   Descriptors are numbered here, not by the host: 0, 1 and 2 are the standard streams and open
   answers the lowest number above them that is free, whatever descriptors the host process holds. */
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#include "host_sys.h"

/* The descriptors a program may hold at once, the standard streams among them. */
#define FDS 16

/* The host's descriptor behind each of the program's, -1 where it is not open. */
static int host_fd[FDS] = {0, 1, 2, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};

/* yalibc's number (Linux's) for the host's error number e. */
static int number(int e)
{
    switch (e) {
    case EPERM: return 1;
    case ENOENT: return 2;
    case EINTR: return 4;
    case EIO: return 5;
    case ENXIO: return 6;
    case EBADF: return 9;
    case EAGAIN: return 11;
    case ENOMEM: return 12;
    case EACCES: return 13;
    case EFAULT: return 14;
    case EBUSY: return 16;
    case EEXIST: return 17;
    case EXDEV: return 18;
    case ENODEV: return 19;
    case ENOTDIR: return 20;
    case EISDIR: return 21;
    case EINVAL: return 22;
    case ENFILE: return 23;
    case EMFILE: return 24;
    case ENOTTY: return 25;
    case ETXTBSY: return 26;
    case EFBIG: return 27;
    case ENOSPC: return 28;
    case ESPIPE: return 29;
    case EROFS: return 30;
    case EMLINK: return 31;
    case EPIPE: return 32;
    case ENAMETOOLONG: return 36;
    case ENOTEMPTY: return 39;
    case ELOOP: return 40;
    case EOVERFLOW: return 75;
    default: return 5;
    }
}

/* The host's descriptor for the program's fd, or -1. */
static int host_of(int fd)
{
    return fd >= 0 && fd < FDS ? host_fd[fd] : -1;
}

/* The host's path for the program's path, written to out (PATH_MAX bytes): the path beneath the
   root. Answers 0, or yalibc's error number: EACCES with no root or for a path that climbs out of
   it, ENOENT for an empty one, ENAMETOOLONG. */
static int resolve(const char *path, char *out)
{
    const char *root = getenv("YALIBC_TEST_ROOT"), *p = path;
    size_t n;

    if (!root || !*root)
        return 13;
    if (!*path)
        return 2;
    while (*p) {
        size_t k = strcspn(p, "/");

        if (k == 2 && p[0] == '.' && p[1] == '.')
            return 13;
        p += k;
        while (*p == '/')
            p++;
    }
    while (*path == '/')
        path++;
    n = strlen(root);
    if (n + 1 + strlen(path) + 1 > PATH_MAX)
        return 36;
    memcpy(out, root, n);
    out[n] = '/';
    strcpy(out + n + 1, path);
    return 0;
}

long __yalibc_host_sys_read(int fd, void *buf, unsigned long n)
{
    int h = host_of(fd);
    ssize_t r;

    if (h < 0)
        return -9;
    r = read(h, buf, n);
    return r < 0 ? -number(errno) : r;
}

long __yalibc_host_sys_write(int fd, const void *buf, unsigned long n)
{
    int h = host_of(fd);
    ssize_t r;

    if (h < 0)
        return -9;
    r = write(h, buf, n);
    return r < 0 ? -number(errno) : r;
}

int __yalibc_host_sys_open(const char *path, int flags, int mode)
{
    char full[PATH_MAX];
    int e = resolve(path, full), fd, h, f;
    struct stat st;

    if (e)
        return -e;
    for (fd = 3; fd < FDS && host_fd[fd] >= 0; fd++)
        ;
    if (fd == FDS)
        return -24;
    f = (flags & 3) == 0 ? O_RDONLY : (flags & 3) == 1 ? O_WRONLY : O_RDWR;
    if (flags & 4)
        f |= O_CREAT;
    if (flags & 8)
        f |= O_TRUNC;
    if (flags & 16)
        f |= O_APPEND;
    if (flags & 32)
        f |= O_EXCL;
    h = open(full, f, mode & 0777);
    if (h < 0)
        return -number(errno);
    /* No descriptor is a directory's: the host opens one for reading, the stub's contract is EISDIR. */
    if (fstat(h, &st) == 0 && S_ISDIR(st.st_mode)) {
        close(h);
        return -21;
    }
    host_fd[fd] = h;
    return fd;
}

int __yalibc_host_sys_close(int fd)
{
    int h = host_of(fd);

    if (h < 0)
        return -9;
    host_fd[fd] = -1;
    /* The standard streams' host descriptors stay open for the runner to read to their end. */
    if (fd > 2 && close(h) < 0)
        return -number(errno);
    return 0;
}

long __yalibc_host_sys_lseek(int fd, long offset, int whence)
{
    int h = host_of(fd);
    off_t r;

    if (h < 0)
        return -9;
    if (whence < 0 || whence > 2)
        return -22;
    /* The standard streams are a console and never seek, whatever the runner gave the process for
       them (a file of input, /dev/null, a pipe), so a program answers the same however it is run. */
    if (fd <= 2)
        return -29;
    r = lseek(h, offset, whence == 0 ? SEEK_SET : whence == 1 ? SEEK_CUR : SEEK_END);
    return r < 0 ? -number(errno) : (long)r;
}

int __yalibc_host_sys_isatty(int fd)
{
    static const char *const names[3] = {"stdin", "stdout", "stderr"};
    const char *t = getenv("YALIBC_TEST_TTYS"), *at;
    size_t n;

    if (host_of(fd) < 0)
        return -9;
    if (fd > 2 || !t)
        return -25;
    n = strlen(names[fd]);
    for (at = t; (at = strstr(at, names[fd])) != NULL; at += n)
        if ((at == t || at[-1] == ',') && (at[n] == ',' || !at[n]))
            return 1;
    return -25;
}

int __yalibc_host_sys_unlink(const char *path)
{
    char full[PATH_MAX];
    int e = resolve(path, full);
    struct stat st;

    if (e)
        return -e;
    /* A directory is EISDIR, Linux's answer as the error numbers are Linux's; the host's is EPERM. */
    if (lstat(full, &st) == 0 && S_ISDIR(st.st_mode))
        return -21;
    return unlink(full) < 0 ? -number(errno) : 0;
}

int __yalibc_host_sys_rename(const char *from, const char *to)
{
    char a[PATH_MAX], b[PATH_MAX];
    int e = resolve(from, a);

    if (!e)
        e = resolve(to, b);
    if (e)
        return -e;
    return rename(a, b) < 0 ? -number(errno) : 0;
}

/* The program's clock is a count of its own readings and not the host's time, so that a program
   prints the same on every run and a wait of seconds takes none: every reading is later than the
   last, two back to back are one cycle apart, and a wait ends at the reading that reaches it. */
unsigned long long __yalibc_host_sys_clock(void)
{
    static unsigned long long readings;

    return ++readings;
}

long long __yalibc_host_sys_time(void)
{
    static long long start;
    static int known;

    if (!known) {
        const char *t = getenv("YALIBC_TEST_TIME");

        start = t ? strtoll(t, NULL, 10) : (long long)time(NULL);
        known = 1;
    }
    return start;
}

void __yalibc_host_sys_exit(int status)
{
    _exit(status);
}

void *__yalibc_host_sys_sbrk(long incr)
{
    static char *base, *brk;
    static unsigned long size;

    if (!base) {
        const char *h = getenv("YALIBC_TEST_HEAP");
        void *m;

        size = h ? strtoul(h, NULL, 10) : 1048576UL;
        m = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
        if (m == MAP_FAILED)
            return NULL;
        base = brk = m;
    }
    if (incr < 0 ? -incr > brk - base : (unsigned long)incr > size - (unsigned long)(brk - base))
        return NULL;
    brk += incr;
    return brk - incr;
}
