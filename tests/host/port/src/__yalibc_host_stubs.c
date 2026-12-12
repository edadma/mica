/* The host port's system stubs (README.md § Porting), each over the host service of host_sys.h: a
   failing one answers -1 with errno set to the number the service answered, _isatty 0, and _time and
   _clock never fail. _abort ends the program with status 134, 128 + SIGABRT, as a shell reports a
   program ended by that signal. */
#include <errno.h>
#include "__port.h"
#include "host_sys.h"

int _read(int fd, void *buf, unsigned int n)
{
    long r = __yalibc_host_sys_read(fd, buf, n);

    if (r < 0) {
        errno = (int)-r;
        return -1;
    }
    return (int)r;
}

int _write(int fd, const void *buf, unsigned int n)
{
    long r = __yalibc_host_sys_write(fd, buf, n);

    if (r < 0) {
        errno = (int)-r;
        return -1;
    }
    return (int)r;
}

int _open(const char *path, int flags, int mode)
{
    int r = __yalibc_host_sys_open(path, flags, mode);

    if (r < 0) {
        errno = -r;
        return -1;
    }
    return r;
}

int _close(int fd)
{
    int r = __yalibc_host_sys_close(fd);

    if (r < 0) {
        errno = -r;
        return -1;
    }
    return 0;
}

long _lseek(int fd, long offset, int whence)
{
    long r = __yalibc_host_sys_lseek(fd, offset, whence);

    if (r < 0) {
        errno = (int)-r;
        return -1;
    }
    return r;
}

int _isatty(int fd)
{
    int r = __yalibc_host_sys_isatty(fd);

    if (r < 0) {
        errno = -r;
        return 0;
    }
    return 1;
}

int _unlink(const char *path)
{
    int r = __yalibc_host_sys_unlink(path);

    if (r < 0) {
        errno = -r;
        return -1;
    }
    return 0;
}

int _rename(const char *from, const char *to)
{
    int r = __yalibc_host_sys_rename(from, to);

    if (r < 0) {
        errno = -r;
        return -1;
    }
    return 0;
}

long long _time(void)
{
    return __yalibc_host_sys_time();
}

unsigned long long _clock(void)
{
    return __yalibc_host_sys_clock();
}

void _exit(int status)
{
    __yalibc_host_sys_exit(status);
    for (;;)
        ;
}

void _abort(void)
{
    _exit(134);
}

void *_sbrk(int incr)
{
    void *p = __yalibc_host_sys_sbrk(incr);

    if (!p) {
        errno = ENOMEM;
        return (void *)-1;
    }
    return p;
}
