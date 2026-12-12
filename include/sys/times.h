/* POSIX.1-2024's sys/times.h (docs/libc.md § Process and identity): the processor times of the
   process and of its children, in the ticks sysconf(_SC_CLK_TCK) counts in a second. */
#ifndef _SYS_TIMES_H
#define _SYS_TIMES_H

#ifndef __YALIBC_CLOCK_T
#define __YALIBC_CLOCK_T
typedef unsigned long clock_t;
#endif

/* The time used in the program, in the system for it, and the same of the children waited for. */
struct tms {
    clock_t tms_utime;
    clock_t tms_stime;
    clock_t tms_cutime;
    clock_t tms_cstime;
};

clock_t times(struct tms *buffer);

#endif
