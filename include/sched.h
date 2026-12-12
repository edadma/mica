/* Scheduling (POSIX.1-2024 <sched.h>). yalibc runs one process of one thread and has no scheduler:
   the process runs under SCHED_OTHER at priority 0, the only priority of that policy, and no call
   moves it to another; SCHED_FIFO's and SCHED_RR's priorities are 1 to 32. The process is named by
   its id or by 0, any other id naming none. The functions set errno. */
#ifndef _SCHED_H
#define _SCHED_H

#include <sys/types.h>
#include <time.h>

/* The scheduling parameters; spawn.h has them under the same guard. */
#ifndef __YALIBC_STRUCT_SCHED_PARAM
#define __YALIBC_STRUCT_SCHED_PARAM
struct sched_param {
    int sched_priority;
};
#endif

#define SCHED_OTHER 0
#define SCHED_FIFO 1
#define SCHED_RR 2

int sched_get_priority_max(int policy);
int sched_get_priority_min(int policy);
int sched_getparam(pid_t pid, struct sched_param *param);
int sched_getscheduler(pid_t pid);
int sched_rr_get_interval(pid_t pid, struct timespec *interval);
int sched_setparam(pid_t pid, const struct sched_param *param);
int sched_setscheduler(pid_t pid, int policy, const struct sched_param *param);
int sched_yield(void);

#endif
