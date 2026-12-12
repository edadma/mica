/* POSIX.1-2024's sys/time.h: a time in seconds and microseconds, struct
   timeval, and utimes, which would set a file's times with it. No stub sets a time, so utimes answers
   -1 with errno ENOSYS until a port supplies its own. */
#ifndef _SYS_TIME_H
#define _SYS_TIME_H

#ifndef __YALIBC_TIME_T
#define __YALIBC_TIME_T
typedef long long time_t;
#endif

#ifndef __YALIBC_SUSECONDS_T
#define __YALIBC_SUSECONDS_T
typedef long suseconds_t;
#endif

#ifndef __YALIBC_STRUCT_TIMEVAL
#define __YALIBC_STRUCT_TIMEVAL
struct timeval {
    time_t tv_sec;       /* seconds */
    suseconds_t tv_usec; /* microseconds, 0 to 999999 */
};
#endif

int utimes(const char *path, const struct timeval times[2]);

/* fd_set, FD_CLR, FD_ISSET, FD_SET, FD_ZERO, FD_SETSIZE and select, which POSIX.1-2024 has this header
   give as sys/select.h does; that header's other symbols come with them, as it allows. */
#include <sys/select.h>

#endif
