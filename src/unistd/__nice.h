/* The process's nice value, which nice, getpriority and setpriority share: from 0, where it starts,
   up to NZERO - 1. Nothing schedules by it; it is kept so that each of the three answers what the
   others set. It never goes down: that would take privileges the process has not. */
#ifndef __YALIBC_NICE_H
#define __YALIBC_NICE_H

extern int __yalibc_nice;

#endif
