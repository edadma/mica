/* The integer limits at the target's widths: char 8 bits, short 16, int @INT_BITS@, long long 64,
   and long as the port's values give it. A build writes the values in from the port's for the int
   the library is built for; the port's configuration header refuses a unit compiled for another.
   Plain char is signed or unsigned as the compiler has it, and the library works with either;
   the compiler predefines __CHAR_UNSIGNED__ when it is unsigned, as gcc and clang do. A limit of
   a type that promotes to int is an int constant (C99 §5.2.4.2.1). A multibyte character is UTF-8,
   the "C" locale's and the only one, of at most three bytes where the port's wchar_t is of 16 bits
   and four where it is wider (its WCHAR_MAX above 0xFFFF). */
#ifndef _LIMITS_H
#define _LIMITS_H

#include <@CONFIG_HEADER@>

#define CHAR_BIT 8
#if @WCHAR_MAX@ > 0xFFFF
#define MB_LEN_MAX 4
#else
#define MB_LEN_MAX 3
#endif

#define SCHAR_MIN (-128)
#define SCHAR_MAX 127
#define UCHAR_MAX 255
#ifdef __CHAR_UNSIGNED__
#define CHAR_MIN 0
#define CHAR_MAX 255
#else
#define CHAR_MIN (-128)
#define CHAR_MAX 127
#endif

#define SHRT_MIN (-32767 - 1)
#define SHRT_MAX 32767
#define USHRT_MAX @USHRT_MAX@
#define INT_MIN @INT_MIN@
#define INT_MAX @INT_MAX@
#define UINT_MAX @UINT_MAX@

#define LONG_MIN @LONG_MIN@
#define LONG_MAX @LONG_MAX@
#define ULONG_MAX @ULONG_MAX@

#define LLONG_MIN (-9223372036854775807LL - 1)
#define LLONG_MAX 9223372036854775807LL
#define ULLONG_MAX 0xFFFFFFFFFFFFFFFFuLL

/* POSIX's greatest ssize_t (stdio.h): size_t's signed type, of the port's pointer width. */
#define SSIZE_MAX @PTRDIFF_MAX@

/* POSIX's greatest count in a regular expression's interval, \{m,n\} or {m,n} (regex.h): the least
   POSIX allows. */
#define RE_DUP_MAX 255

/* POSIX's widths of long and int; long's follows LONG_MAX, the one the target writes in. */
#if LONG_MAX > 2147483647L
#define LONG_BIT 64
#else
#define LONG_BIT 32
#endif
#define WORD_BIT @INT_BITS@

/* POSIX's minimum values: the least any conforming system gives each limit. */
#define _POSIX_CLOCKRES_MIN 20000000L
#define _POSIX_AIO_LISTIO_MAX 2
#define _POSIX_AIO_MAX 1
#define _POSIX_ARG_MAX 4096
#define _POSIX_CHILD_MAX 25
#define _POSIX_DELAYTIMER_MAX 32
#define _POSIX_HOST_NAME_MAX 255
#define _POSIX_LINK_MAX 8
#define _POSIX_LOGIN_NAME_MAX 9
#define _POSIX_MAX_CANON 255
#define _POSIX_MAX_INPUT 255
#define _POSIX_MQ_OPEN_MAX 8
#define _POSIX_MQ_PRIO_MAX 32
#define _POSIX_NAME_MAX 14
#define _POSIX_NGROUPS_MAX 8
#define _POSIX_OPEN_MAX 20
#define _POSIX_PATH_MAX 256
#define _POSIX_PIPE_BUF 512
#define _POSIX_RE_DUP_MAX 255
#define _POSIX_RTSIG_MAX 8
#define _POSIX_SEM_NSEMS_MAX 256
#define _POSIX_SEM_VALUE_MAX 32767
#define _POSIX_SIGQUEUE_MAX 32
#define _POSIX_SSIZE_MAX 32767
#define _POSIX_SS_REPL_MAX 4
#define _POSIX_STREAM_MAX 8
#define _POSIX_SYMLINK_MAX 255
#define _POSIX_SYMLOOP_MAX 8
#define _POSIX_THREAD_DESTRUCTOR_ITERATIONS 4
#define _POSIX_THREAD_KEYS_MAX 128
#define _POSIX_THREAD_THREADS_MAX 64
#define _POSIX_TIMER_MAX 32
#define _POSIX_TTY_NAME_MAX 9
#define _POSIX_TZNAME_MAX 6
#define _POSIX2_BC_BASE_MAX 99
#define _POSIX2_BC_DIM_MAX 2048
#define _POSIX2_BC_SCALE_MAX 99
#define _POSIX2_BC_STRING_MAX 1000
#define _POSIX2_CHARCLASS_NAME_MAX 14
#define _POSIX2_COLL_WEIGHTS_MAX 2
#define _POSIX2_EXPR_NEST_MAX 32
#define _POSIX2_LINE_MAX 2048
#define _POSIX2_RE_DUP_MAX 255
#define _XOPEN_IOV_MAX 16
#define _XOPEN_NAME_MAX 255
#define _XOPEN_PATH_MAX 1024

/* The limits that never change at run time, each the least POSIX allows unless yalibc holds more:
   atexit's 32 registrations (stdlib.h), and the 32 timers timer_create's table holds (time.h). A
   limit the system stubs cannot bound — ARG_MAX, CHILD_MAX, OPEN_MAX, STREAM_MAX, PAGESIZE — is left
   out, as are those of options yalibc does not support (MQ_OPEN_MAX, MQ_PRIO_MAX, SS_REPL_MAX) and
   PTHREAD_THREADS_MAX, whose least value is more than the one process's one thread could use;
   sysconf answers each. */
#define AIO_LISTIO_MAX 2
#define AIO_MAX 1
#define AIO_PRIO_DELTA_MAX 0
#define ATEXIT_MAX 32
#define DELAYTIMER_MAX 32
#define HOST_NAME_MAX 255
#define IOV_MAX 16
#define LOGIN_NAME_MAX 9
#define PTHREAD_DESTRUCTOR_ITERATIONS 4
#define PTHREAD_KEYS_MAX 128
#define PTHREAD_STACK_MIN 0
#define RTSIG_MAX 8
#define SEM_NSEMS_MAX 256
#define SEM_VALUE_MAX 32767
#define SIGQUEUE_MAX 32
#define SYMLOOP_MAX 8
#define TIMER_MAX 32
#define TTY_NAME_MAX 9
#define TZNAME_MAX 6

/* The pathname variables, the same for every file (pathconf answers them too): a file's size is
   counted in off_t, a long, so its bits are long's, and a path name is 256 bytes with its null, a file
   name 255. */
#define FILESIZEBITS LONG_BIT
#define LINK_MAX 8
#define MAX_CANON 255
#define MAX_INPUT 255
#define NAME_MAX 255
#define PATH_MAX 256
#define PIPE_BUF 512
#define SYMLINK_MAX 255
#define TEXTDOMAIN_MAX 252

/* The utility limits, the least POSIX allows; NGROUPS_MAX is the least too, though a process here
   has no supplementary groups. */
#define BC_BASE_MAX 99
#define BC_DIM_MAX 2048
#define BC_SCALE_MAX 99
#define BC_STRING_MAX 1000
#define CHARCLASS_NAME_MAX 14
#define COLL_WEIGHTS_MAX 2
#define EXPR_NEST_MAX 32
#define LINE_MAX 2048
#define NGROUPS_MAX 8

/* getentropy's most bytes, the message catalogues' limits, the most signals a sigset_t of 64 bits
   holds, and the default nice value. */
#define GETENTROPY_MAX 256
#define NL_ARGMAX 9
#define NL_LANGMAX 14
#define NL_MSGMAX 32767
#define NL_SETMAX 255
#define NL_TEXTMAX 2048
#define NSIG_MAX 64
#define NZERO 20

#endif
