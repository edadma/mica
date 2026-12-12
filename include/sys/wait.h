/* POSIX.1-2024's sys/wait.h (docs/libc.md § Process and identity): what a child's status says, the
   options of the waits, and wait, waitpid and waitid. The process has no child and can make none, so
   each wait fails with ECHILD. The status macros and WNOHANG and WUNTRACED are stdlib.h's, spelled
   the same; signal.h's names come with this header, as POSIX allows, for siginfo_t. */
#ifndef _SYS_WAIT_H
#define _SYS_WAIT_H

#include <signal.h>

#ifndef __YALIBC_ID_T
#define __YALIBC_ID_T
typedef unsigned int id_t;
#endif

/* waitpid's options — do not wait, and report a stopped child, a continued one — and waitid's: a
   child that has exited, stopped, continued, and leave the child waitable. */
#define WNOHANG 1
#define WUNTRACED 2
#define WSTOPPED 2
#define WEXITED 4
#define WCONTINUED 8
#define WNOWAIT 16

/* A status, encoded as Linux does: an exit's status in bits 8–15 over zeros, a terminating signal in
   bits 0–6 with bit 7 for a core dump, a stop as 0x7F with the signal in bits 8–15, a continuing as
   0xFFFF. */
#define WEXITSTATUS(stat_val) (((stat_val) >> 8) & 0xFF)
#define WTERMSIG(stat_val) ((stat_val) & 0x7F)
#define WSTOPSIG(stat_val) WEXITSTATUS(stat_val)
#define WIFEXITED(stat_val) (WTERMSIG(stat_val) == 0)
#define WIFSIGNALED(stat_val) (WTERMSIG(stat_val) != 0 && WTERMSIG(stat_val) != 0x7F)
#define WIFSTOPPED(stat_val) (((stat_val) & 0xFF) == 0x7F)
#define WCOREDUMP(stat_val) (((stat_val) & 0x80) != 0)
#define WIFCONTINUED(stat_val) (((stat_val) & 0xFFFF) == 0xFFFF)

/* Which children waitid waits for: any, the one of an id, those of a group. */
typedef enum { P_ALL, P_PID, P_PGID } idtype_t;

pid_t wait(int *stat_loc);
pid_t waitpid(pid_t pid, int *stat_loc, int options);
int waitid(idtype_t idtype, id_t id, siginfo_t *infop, int options);

#endif
