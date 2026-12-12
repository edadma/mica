/* What yalibc's core takes from the host port (README.md § Porting): the system stubs with the O_
   flags of _open, their word types, the rate _clock counts at and the sizes of the library's buffers.
   The core includes this header and no other of the port's. */
#ifndef __YALIBC_PORT_H
#define __YALIBC_PORT_H

/* _open's flags are fcntl.h's O_RDONLY, O_WRONLY, O_RDWR, O_CREAT, O_TRUNC, O_APPEND and O_EXCL. */
#include <fcntl.h>

/* The types the stubs take and answer for a descriptor, a count or a status, and for a count of
   bytes. */
#define __YALIBC_SYS_INT int
#define __YALIBC_SYS_UINT unsigned int

/* The bytes of stdin's and stdout's static buffers and of a buffer fopen takes from malloc. */
#define __YALIBC_CONFIG_STREAM_BUFFER 128

/* The bytes printf and fprintf gather before putting them on the stream. */
#define __YALIBC_CONFIG_SINK_BUFFER 32

/* The cycles _clock counts in a second. The clock is a count of the program's readings (_clock.c),
   so the rate is a choice: the one the suite's expectations name, 3333 1/3 ns a cycle. */
#define __YALIBC_CYCLES_PER_SECOND 300000

/* The machine uname names. */
#define __YALIBC_MACHINE "host"

int _read(int fd, void *buf, unsigned int n);
int _write(int fd, const void *buf, unsigned int n);
int _open(const char *path, int flags, int mode);
int _close(int fd);
long _lseek(int fd, long offset, int whence);
int _isatty(int fd);
int _unlink(const char *path);
int _rename(const char *from, const char *to);
long long _time(void);
unsigned long long _clock(void);
_Noreturn void _exit(int status);
_Noreturn void _abort(void);
void *_sbrk(int incr);

#endif
