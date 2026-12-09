/* POSIX.1-2024's unistd.h, the part that needs no system (docs/libc.md § Command options): getopt
   and its four variables. The system's interfaces (read, write, close, …) are not declared: a Bitty8
   program reaches the system through sys/b8stubs.h. getopt and each variable are their own members
   of libc.b8a, so a program defining any of them keeps its own. */
#ifndef _UNISTD_H
#define _UNISTD_H

extern char *optarg;
extern int opterr, optind, optopt;

int getopt(int argc, char *const argv[], const char *optstring);

#endif
