/* The host's services as the host port's stubs call them (README.md beside port/): each function is
   defined in host_sys.c, compiled against the host's own headers into a dynamic library of its own,
   and declared here with base types alone so that both sides read the same declaration. A function
   that can fail answers a negative number, minus the error number as yalibc's errno.h has it. */
#ifndef __YALIBC_HOST_SYS_H
#define __YALIBC_HOST_SYS_H

long __yalibc_host_sys_read(int fd, void *buf, unsigned long n);
long __yalibc_host_sys_write(int fd, const void *buf, unsigned long n);
/* flags: bit 0-1 the access mode (0 read, 1 write, 2 both), 4 create, 8 truncate, 16 append,
   32 exclusive. */
int __yalibc_host_sys_open(const char *path, int flags, int mode);
int __yalibc_host_sys_close(int fd);
long __yalibc_host_sys_lseek(int fd, long offset, int whence);
int __yalibc_host_sys_isatty(int fd);
int __yalibc_host_sys_unlink(const char *path);
int __yalibc_host_sys_rename(const char *from, const char *to);
/* The calendar time at the program's start, seconds since the Epoch, which stays as it is; and the
   count of the readings the program has taken of its clock, this one among them. */
long long __yalibc_host_sys_time(void);
unsigned long long __yalibc_host_sys_clock(void);
void __yalibc_host_sys_exit(int status);
/* The break moved by incr bytes: the old break, or a null pointer where the heap has no such room. */
void *__yalibc_host_sys_sbrk(long incr);

#endif
