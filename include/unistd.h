/* POSIX.1-2024's unistd.h (docs/libc.md § Descriptors, § Command options, § Clocks and sleeping):
   getopt and its four variables, the descriptor functions read, write, close, lseek, isatty, unlink
   and _exit, over the port's system stubs, and sleep, over time.h's clock_nanosleep. Each function and variable is its own member of the library, so a program
   defining any of them keeps its own; _exit is the port's stub itself (sys/b8stubs.h on Bitty8). */
#ifndef _UNISTD_H
#define _UNISTD_H

#ifndef __YALIBC_SIZE_T
#define __YALIBC_SIZE_T
typedef @SIZE_TYPE@ size_t;
#endif

/* POSIX's signed size, which read and write answer: size_t's signed type, as stdio.h has it. */
#ifndef __YALIBC_SSIZE_T
#define __YALIBC_SSIZE_T
typedef @PTRDIFF_TYPE@ ssize_t;
#endif

/* A file offset, which lseek takes and answers: long, the type of the offsets fseek and ftell take
   and of the port's _lseek, as fcntl.h has it. */
#ifndef __YALIBC_OFF_T
#define __YALIBC_OFF_T
typedef long off_t;
#endif

#define NULL ((void *)0)

/* The descriptors of the standard streams. */
#define STDIN_FILENO 0
#define STDOUT_FILENO 1
#define STDERR_FILENO 2

/* lseek's whence, the values stdio.h gives fseek's. */
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2

extern char *optarg;
extern int opterr, optind, optopt;

int getopt(int argc, char *const argv[], const char *optstring);

ssize_t read(int fildes, void *buf, size_t nbyte);
ssize_t write(int fildes, const void *buf, size_t nbyte);
int close(int fildes);
off_t lseek(int fildes, off_t offset, int whence);
int isatty(int fildes);
int unlink(const char *path);
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Noreturn
#endif
void _exit(int status);

unsigned sleep(unsigned seconds);

#endif
