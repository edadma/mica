/* POSIX.1-2024's unistd.h (README.md
   § Configuration): its constants, getopt and its four variables, the descriptor functions read,
   write, close, lseek, isatty, unlink and _exit, over the port's system stubs, sleep, over time.h's
   clock_nanosleep, and sysconf, pathconf, fpathconf and confstr. Each function and variable is its own member of the library, so a program
   defining any of them keeps its own; _exit is the port's stub itself. */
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

/* Process, user and group ids, as sys/types.h has them. */
#ifndef __YALIBC_PID_T
#define __YALIBC_PID_T
typedef int pid_t;
#endif

#ifndef __YALIBC_UID_T
#define __YALIBC_UID_T
typedef unsigned int uid_t;
#endif

#ifndef __YALIBC_GID_T
#define __YALIBC_GID_T
typedef unsigned int gid_t;
#endif

/* A signed integer that holds a pointer, as stdint.h has it. */
#ifndef __YALIBC_INTPTR_T
#define __YALIBC_INTPTR_T
typedef @INTPTR_TYPE@ intptr_t;
#endif

#define NULL ((void *)0)

/* The version of POSIX.1 and of its Shell and Utilities volume this library follows. It does not
   claim the XSI option: XSI's least PATH_MAX is 1024, and yalibc's is 256, so _XOPEN_VERSION and the
   _XOPEN_ options are left out and sysconf answers -1 for them. */
#define _POSIX_VERSION 202405L
#define _POSIX2_VERSION 202405L

/* The options. Each one POSIX.1-2024 makes mandatory is 202405L, or greater than zero where the page
   asks only that; an optional one is 202405L where its functions work here; one whose functions can
   only fail here is 0, "supported for compilation", and sysconf answers -1 for it, "not at run
   time" (README.md § Configuration). An option for utilities or for programming environments
   (int is narrower than ILP32's) is -1. */
#define _POSIX_ADVISORY_INFO 202405L
#define _POSIX_ASYNCHRONOUS_IO 202405L
#define _POSIX_BARRIERS 202405L
#define _POSIX_CHOWN_RESTRICTED 1
#define _POSIX_CLOCK_SELECTION 202405L
#define _POSIX_CPUTIME 202405L
#define _POSIX_DEVICE_CONTROL 0
#define _POSIX_FSYNC 202405L
#define _POSIX_IPV6 0
#define _POSIX_JOB_CONTROL 1
#define _POSIX_MAPPED_FILES 202405L
#define _POSIX_MEMLOCK 0
#define _POSIX_MEMLOCK_RANGE 0
#define _POSIX_MEMORY_PROTECTION 202405L
#define _POSIX_MESSAGE_PASSING 0
#define _POSIX_MONOTONIC_CLOCK 202405L
#define _POSIX_NO_TRUNC 1
#define _POSIX_PRIORITIZED_IO 0
#define _POSIX_PRIORITY_SCHEDULING 0
#define _POSIX_RAW_SOCKETS 0
#define _POSIX_READER_WRITER_LOCKS 202405L
#define _POSIX_REALTIME_SIGNALS 202405L
#define _POSIX_REGEXP 1
#define _POSIX_SAVED_IDS 1
#define _POSIX_SEMAPHORES 202405L
#define _POSIX_SHARED_MEMORY_OBJECTS 0
#define _POSIX_SHELL 1
#define _POSIX_SPAWN 0
#define _POSIX_SPIN_LOCKS 202405L
#define _POSIX_SPORADIC_SERVER 0
#define _POSIX_SYNCHRONIZED_IO 202405L
#define _POSIX_THREAD_ATTR_STACKADDR 0
#define _POSIX_THREAD_ATTR_STACKSIZE 0
#define _POSIX_THREAD_CPUTIME 0
#define _POSIX_THREAD_PRIO_INHERIT 0
#define _POSIX_THREAD_PRIO_PROTECT 0
#define _POSIX_THREAD_PRIORITY_SCHEDULING 0
#define _POSIX_THREAD_PROCESS_SHARED 0
#define _POSIX_THREAD_ROBUST_PRIO_INHERIT 0
#define _POSIX_THREAD_ROBUST_PRIO_PROTECT 0
#define _POSIX_THREAD_SAFE_FUNCTIONS 202405L
#define _POSIX_THREAD_SPORADIC_SERVER 0
#define _POSIX_THREADS 202405L
#define _POSIX_TIMEOUTS 202405L
#define _POSIX_TIMERS 202405L
#define _POSIX_TYPED_MEMORY_OBJECTS (-1)
#define _POSIX_V7_ILP32_OFF32 (-1)
#define _POSIX_V7_ILP32_OFFBIG (-1)
#define _POSIX_V7_LP64_OFF64 (-1)
#define _POSIX_V7_LPBIG_OFFBIG (-1)
#define _POSIX_V8_ILP32_OFF32 (-1)
#define _POSIX_V8_ILP32_OFFBIG (-1)
#define _POSIX_V8_LP64_OFF64 (-1)
#define _POSIX_V8_LPBIG_OFFBIG (-1)
#define _POSIX2_C_BIND 202405L
#define _POSIX2_C_DEV (-1)
#define _POSIX2_CHAR_TERM 1
#define _POSIX2_FORT_RUN (-1)
#define _POSIX2_LOCALEDEF (-1)
#define _POSIX2_SW_DEV (-1)
#define _POSIX2_UPE (-1)

/* The options that hold for every file alike: every file takes asynchronous input and output (each
   operation complete when it is asked for), synchronized input and output and posix_fallocate, none
   takes prioritized input and output, timestamps are whole seconds, and no symbolic link can be
   made. */
#define _POSIX_ASYNC_IO 1
#define _POSIX_FALLOC 1
#define _POSIX_PRIO_IO (-1)
#define _POSIX_SYNC_IO 1
#define _POSIX_TIMESTAMP_RESOLUTION 1000000000L
#define _POSIX2_SYMLINKS (-1)

/* The character that disables a terminal's special character. */
#define _POSIX_VDISABLE 0

/* open's flags for a descriptor closed by exec and by fork, as fcntl.h has them. */
#define O_CLOEXEC 0x0040
#define O_CLOFORK 0x0080

/* access's and faccessat's tests: existence, then read, write and search permission, each its own
   bit. */
#define F_OK 0
#define R_OK 4
#define W_OK 2
#define X_OK 1

/* The descriptors of the standard streams. */
#define STDIN_FILENO 0
#define STDOUT_FILENO 1
#define STDERR_FILENO 2

/* lseek's whence, the values stdio.h gives fseek's, then the next hole and the next data. */
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
#define SEEK_DATA 3
#define SEEK_HOLE 4

/* lockf's functions. */
#define F_ULOCK 0
#define F_LOCK 1
#define F_TLOCK 2
#define F_TEST 3

/* posix_close's flag. */
#define POSIX_CLOSE_RESTART 1

/* confstr's names. */
#define _CS_PATH 1
#define _CS_POSIX_V8_ILP32_OFF32_CFLAGS 2
#define _CS_POSIX_V8_ILP32_OFF32_LDFLAGS 3
#define _CS_POSIX_V8_ILP32_OFF32_LIBS 4
#define _CS_POSIX_V8_ILP32_OFFBIG_CFLAGS 5
#define _CS_POSIX_V8_ILP32_OFFBIG_LDFLAGS 6
#define _CS_POSIX_V8_ILP32_OFFBIG_LIBS 7
#define _CS_POSIX_V8_LP64_OFF64_CFLAGS 8
#define _CS_POSIX_V8_LP64_OFF64_LDFLAGS 9
#define _CS_POSIX_V8_LP64_OFF64_LIBS 10
#define _CS_POSIX_V8_LPBIG_OFFBIG_CFLAGS 11
#define _CS_POSIX_V8_LPBIG_OFFBIG_LDFLAGS 12
#define _CS_POSIX_V8_LPBIG_OFFBIG_LIBS 13
#define _CS_POSIX_V8_THREADS_CFLAGS 14
#define _CS_POSIX_V8_THREADS_LDFLAGS 15
#define _CS_POSIX_V8_WIDTH_RESTRICTED_ENVS 16
#define _CS_V8_ENV 17
#define _CS_POSIX_V7_ILP32_OFF32_CFLAGS 18
#define _CS_POSIX_V7_ILP32_OFF32_LDFLAGS 19
#define _CS_POSIX_V7_ILP32_OFF32_LIBS 20
#define _CS_POSIX_V7_ILP32_OFFBIG_CFLAGS 21
#define _CS_POSIX_V7_ILP32_OFFBIG_LDFLAGS 22
#define _CS_POSIX_V7_ILP32_OFFBIG_LIBS 23
#define _CS_POSIX_V7_LP64_OFF64_CFLAGS 24
#define _CS_POSIX_V7_LP64_OFF64_LDFLAGS 25
#define _CS_POSIX_V7_LP64_OFF64_LIBS 26
#define _CS_POSIX_V7_LPBIG_OFFBIG_CFLAGS 27
#define _CS_POSIX_V7_LPBIG_OFFBIG_LDFLAGS 28
#define _CS_POSIX_V7_LPBIG_OFFBIG_LIBS 29
#define _CS_POSIX_V7_THREADS_CFLAGS 30
#define _CS_POSIX_V7_THREADS_LDFLAGS 31
#define _CS_POSIX_V7_WIDTH_RESTRICTED_ENVS 32
#define _CS_V7_ENV 33

/* pathconf's and fpathconf's names. */
#define _PC_2_SYMLINKS 1
#define _PC_ALLOC_SIZE_MIN 2
#define _PC_ASYNC_IO 3
#define _PC_CHOWN_RESTRICTED 4
#define _PC_FALLOC 5
#define _PC_FILESIZEBITS 6
#define _PC_LINK_MAX 7
#define _PC_MAX_CANON 8
#define _PC_MAX_INPUT 9
#define _PC_NAME_MAX 10
#define _PC_NO_TRUNC 11
#define _PC_PATH_MAX 12
#define _PC_PIPE_BUF 13
#define _PC_PRIO_IO 14
#define _PC_REC_INCR_XFER_SIZE 15
#define _PC_REC_MAX_XFER_SIZE 16
#define _PC_REC_MIN_XFER_SIZE 17
#define _PC_REC_XFER_ALIGN 18
#define _PC_SYMLINK_MAX 19
#define _PC_SYNC_IO 20
#define _PC_TEXTDOMAIN_MAX 21
#define _PC_TIMESTAMP_RESOLUTION 22
#define _PC_VDISABLE 23

/* sysconf's names. */
#define _SC_2_C_BIND 1
#define _SC_2_C_DEV 2
#define _SC_2_CHAR_TERM 3
#define _SC_2_FORT_RUN 4
#define _SC_2_LOCALEDEF 5
#define _SC_2_SW_DEV 6
#define _SC_2_UPE 7
#define _SC_2_VERSION 8
#define _SC_ADVISORY_INFO 9
#define _SC_AIO_LISTIO_MAX 10
#define _SC_AIO_MAX 11
#define _SC_AIO_PRIO_DELTA_MAX 12
#define _SC_ARG_MAX 13
#define _SC_ASYNCHRONOUS_IO 14
#define _SC_ATEXIT_MAX 15
#define _SC_BARRIERS 16
#define _SC_BC_BASE_MAX 17
#define _SC_BC_DIM_MAX 18
#define _SC_BC_SCALE_MAX 19
#define _SC_BC_STRING_MAX 20
#define _SC_CHILD_MAX 21
#define _SC_CLK_TCK 22
#define _SC_CLOCK_SELECTION 23
#define _SC_COLL_WEIGHTS_MAX 24
#define _SC_CPUTIME 25
#define _SC_DELAYTIMER_MAX 26
#define _SC_DEVICE_CONTROL 27
#define _SC_EXPR_NEST_MAX 28
#define _SC_FSYNC 29
#define _SC_GETGR_R_SIZE_MAX 30
#define _SC_GETPW_R_SIZE_MAX 31
#define _SC_HOST_NAME_MAX 32
#define _SC_IOV_MAX 33
#define _SC_IPV6 34
#define _SC_JOB_CONTROL 35
#define _SC_LINE_MAX 36
#define _SC_LOGIN_NAME_MAX 37
#define _SC_MAPPED_FILES 38
#define _SC_MEMLOCK 39
#define _SC_MEMLOCK_RANGE 40
#define _SC_MEMORY_PROTECTION 41
#define _SC_MESSAGE_PASSING 42
#define _SC_MONOTONIC_CLOCK 43
#define _SC_MQ_OPEN_MAX 44
#define _SC_MQ_PRIO_MAX 45
#define _SC_NGROUPS_MAX 46
#define _SC_NPROCESSORS_CONF 47
#define _SC_NPROCESSORS_ONLN 48
#define _SC_NSIG 49
#define _SC_OPEN_MAX 50
#define _SC_PAGE_SIZE 51
#define _SC_PAGESIZE 51
#define _SC_PRIORITIZED_IO 52
#define _SC_PRIORITY_SCHEDULING 53
#define _SC_RAW_SOCKETS 54
#define _SC_RE_DUP_MAX 55
#define _SC_READER_WRITER_LOCKS 56
#define _SC_REALTIME_SIGNALS 57
#define _SC_REGEXP 58
#define _SC_RTSIG_MAX 59
#define _SC_SAVED_IDS 60
#define _SC_SEM_NSEMS_MAX 61
#define _SC_SEM_VALUE_MAX 62
#define _SC_SEMAPHORES 63
#define _SC_SHARED_MEMORY_OBJECTS 64
#define _SC_SHELL 65
#define _SC_SIGQUEUE_MAX 66
#define _SC_SPAWN 67
#define _SC_SPIN_LOCKS 68
#define _SC_SPORADIC_SERVER 69
#define _SC_SS_REPL_MAX 70
#define _SC_STREAM_MAX 71
#define _SC_SYMLOOP_MAX 72
#define _SC_SYNCHRONIZED_IO 73
#define _SC_THREAD_ATTR_STACKADDR 74
#define _SC_THREAD_ATTR_STACKSIZE 75
#define _SC_THREAD_CPUTIME 76
#define _SC_THREAD_DESTRUCTOR_ITERATIONS 77
#define _SC_THREAD_KEYS_MAX 78
#define _SC_THREAD_PRIO_INHERIT 79
#define _SC_THREAD_PRIO_PROTECT 80
#define _SC_THREAD_PRIORITY_SCHEDULING 81
#define _SC_THREAD_PROCESS_SHARED 82
#define _SC_THREAD_ROBUST_PRIO_INHERIT 83
#define _SC_THREAD_ROBUST_PRIO_PROTECT 84
#define _SC_THREAD_SAFE_FUNCTIONS 85
#define _SC_THREAD_SPORADIC_SERVER 86
#define _SC_THREAD_STACK_MIN 87
#define _SC_THREAD_THREADS_MAX 88
#define _SC_THREADS 89
#define _SC_TIMEOUTS 90
#define _SC_TIMER_MAX 91
#define _SC_TIMERS 92
#define _SC_TTY_NAME_MAX 93
#define _SC_TYPED_MEMORY_OBJECTS 94
#define _SC_TZNAME_MAX 95
#define _SC_V8_ILP32_OFF32 96
#define _SC_V8_ILP32_OFFBIG 97
#define _SC_V8_LP64_OFF64 98
#define _SC_V8_LPBIG_OFFBIG 99
#define _SC_V7_ILP32_OFF32 100
#define _SC_V7_ILP32_OFFBIG 101
#define _SC_V7_LP64_OFF64 102
#define _SC_V7_LPBIG_OFFBIG 103
#define _SC_VERSION 104
#define _SC_XOPEN_CRYPT 105
#define _SC_XOPEN_ENH_I18N 106
#define _SC_XOPEN_REALTIME 107
#define _SC_XOPEN_REALTIME_THREADS 108
#define _SC_XOPEN_SHM 109
#define _SC_XOPEN_UNIX 110
#define _SC_XOPEN_UUCP 111
#define _SC_XOPEN_VERSION 112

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

/* The process's id, and the two calls that go with signal.h (README.md § Porting): alarm's time
   for SIGALRM, and pause's wait for a handler to have run. */
pid_t getpid(void);
unsigned alarm(unsigned seconds);
int pause(void);

/* The process and who it is (README.md § Porting). There is one process, 1, with no
   parent, the leader of its group and session, of user and group 0 without privileges, with no
   supplementary groups, no controlling terminal and no other program to run: fork and _Fork fail
   with EAGAIN, the exec functions with ENOSYS, setsid and setpgid with EPERM; the get functions answer
   what is so; a function setting an id succeeds where it changes nothing and fails where it would. nice keeps the
   nice value sys/resource.h's getpriority and setpriority share. */
pid_t fork(void);
pid_t _Fork(void);
int execl(const char *path, const char *arg0, ...);
int execle(const char *path, const char *arg0, ...);
int execlp(const char *file, const char *arg0, ...);
int execv(const char *path, char *const argv[]);
int execve(const char *path, char *const argv[], char *const envp[]);
int execvp(const char *file, char *const argv[]);
int fexecve(int fd, char *const argv[], char *const envp[]);
pid_t getppid(void);
pid_t getpgrp(void);
pid_t getpgid(pid_t pid);
pid_t getsid(pid_t pid);
int setpgid(pid_t pid, pid_t pgid);
pid_t setsid(void);
uid_t getuid(void);
uid_t geteuid(void);
gid_t getgid(void);
gid_t getegid(void);
int setuid(uid_t uid);
int seteuid(uid_t uid);
int setgid(gid_t gid);
int setegid(gid_t gid);
int setreuid(uid_t ruid, uid_t euid);
int setregid(gid_t rgid, gid_t egid);
int setresuid(uid_t ruid, uid_t euid, uid_t suid);
int setresgid(gid_t rgid, gid_t egid, gid_t sgid);
int getresuid(uid_t *restrict ruid, uid_t *restrict euid, uid_t *restrict suid);
int getresgid(gid_t *restrict rgid, gid_t *restrict egid, gid_t *restrict sgid);
int getgroups(int gidsetsize, gid_t grouplist[]);
char *getlogin(void);
int getlogin_r(char *name, size_t namesize);
int gethostname(char *name, size_t namelen);
long gethostid(void);
int nice(int incr);

/* A terminal's name and its foreground process group (README.md § Terminals): no
   path names a terminal and the process has no controlling terminal, so each fails. */
char *ttyname(int fildes);
int ttyname_r(int fildes, char *name, size_t namesize);
pid_t tcgetpgrp(int fildes);
int tcsetpgrp(int fildes, pid_t pgid_id);

/* The configuration (README.md § Configuration): a limit or option by name, for the system, for a
   file named or open, and a string by name. */
long sysconf(int name);
long pathconf(const char *path, int name);
long fpathconf(int fildes, int name);
size_t confstr(int name, char *buf, size_t len);

/* The environment: an array of "name=value" strings ended by a null
   pointer, which getenv searches and setenv, unsetenv and putenv change. A program may read it and
   may point it at an array of its own. */
extern char **environ;

/* Paths (README.md § Porting). access, readlink, unlinkat and their *at forms answer over the port's
   stubs; the working directory, links, directories and ownership have no stub, and each of those
   answers -1 (getcwd a null pointer) with errno ENOSYS until a port supplies its own. */
int access(const char *path, int amode);
int faccessat(int fd, const char *path, int amode, int flag);
int chdir(const char *path);
int fchdir(int fildes);
char *getcwd(char *buf, size_t size);
int link(const char *path1, const char *path2);
int linkat(int fd1, const char *path1, int fd2, const char *path2, int flag);
int symlink(const char *path1, const char *path2);
int symlinkat(const char *path1, int fd, const char *path2);
ssize_t readlink(const char *restrict path, char *restrict buf, size_t bufsize);
ssize_t readlinkat(int fd, const char *restrict path, char *restrict buf, size_t bufsize);
int rmdir(const char *path);
int unlinkat(int fd, const char *path, int flag);
int chown(const char *path, uid_t owner, gid_t group);
int fchown(int fildes, uid_t owner, gid_t group);
int lchown(const char *path, uid_t owner, gid_t group);
int fchownat(int fd, const char *path, uid_t owner, gid_t group, int flag);

/* The rest of the descriptor functions (README.md § Porting): those the stubs serve — pread,
   pwrite, posix_close — those with nothing to do where one process has every file to itself — fsync,
   fdatasync, sync, lockf — and those the system cannot serve, which fail: dup, dup2 (but for a
   descriptor onto itself), dup3, pipe, pipe2, ftruncate, truncate. */
int dup(int fildes);
int dup2(int fildes, int fildes2);
int dup3(int fildes, int fildes2, int flag);
int pipe(int fildes[2]);
int pipe2(int fildes[2], int flag);
ssize_t pread(int fildes, void *buf, size_t nbyte, off_t offset);
ssize_t pwrite(int fildes, const void *buf, size_t nbyte, off_t offset);
int ftruncate(int fildes, off_t length);
int truncate(const char *path, off_t length);
int fsync(int fildes);
int fdatasync(int fildes);
void sync(void);
int posix_close(int fildes, int flag);
int lockf(int fildes, int function, off_t size);

/* swab, which exchanges adjacent bytes, and three with nothing beneath them (README.md
   § Porting): getentropy fails with ENOSYS (EINVAL past GETENTROPY_MAX), crypt
   answers a null pointer with ENOSYS and encrypt sets errno to ENOSYS. */
void swab(const void *restrict src, void *restrict dest, ssize_t nbytes);
int getentropy(void *buffer, size_t length);
char *crypt(const char *key, const char *salt);
void encrypt(char block[64], int edflag);

#endif
