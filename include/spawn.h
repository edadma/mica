/* POSIX.1-2024's spawn.h (docs/libc.md § Spawning): the attributes object and the file actions
   object, which are real — every attribute is kept and read back, every action is recorded in the
   order it was added — and posix_spawn and posix_spawnp, which answer EAGAIN, fork's "the system
   lacked the necessary resources to create another process": no other process can be made. Each
   function is its own member; a port with processes replaces posix_spawn and posix_spawnp with the
   family that shares them (README.md § Porting) and reads the two objects as they are laid out
   here. POSIX lets this header show signal.h's and sched.h's names. */
#ifndef _SPAWN_H
#define _SPAWN_H

#include <sys/types.h>
#include <signal.h>

/* The scheduling parameters, as sched.h has them. */
#ifndef __YALIBC_STRUCT_SCHED_PARAM
#define __YALIBC_STRUCT_SCHED_PARAM
struct sched_param {
    int sched_priority;
};
#endif

/* The flags of an attributes object, each its own bit of a short. */
#define POSIX_SPAWN_RESETIDS 1
#define POSIX_SPAWN_SETPGROUP 2
#define POSIX_SPAWN_SETSIGDEF 4
#define POSIX_SPAWN_SETSIGMASK 8
#define POSIX_SPAWN_SETSCHEDPARAM 16
#define POSIX_SPAWN_SETSCHEDULER 32
#define POSIX_SPAWN_SETSID 64

/* The attributes: what posix_spawnattr_init sets is no flag, process group 0, both sets empty,
   policy 0 and a priority of 0. */
typedef struct {
    short __flags;
    pid_t __pgroup;
    int __policy;
    struct sched_param __param;
    sigset_t __sigdefault;
    sigset_t __sigmask;
} posix_spawnattr_t;

/* One recorded file action, allocated with its path's copy at its end: __kind is one of the five
   below, __fd the descriptor it acts on, and __newfd (dup2), __oflag and __mode (open) and __path
   (open, chdir) are meaningful for the kinds named. */
#define __YALIBC_SPAWN_CLOSE 1
#define __YALIBC_SPAWN_DUP2 2
#define __YALIBC_SPAWN_OPEN 3
#define __YALIBC_SPAWN_CHDIR 4
#define __YALIBC_SPAWN_FCHDIR 5

struct __yalibc_spawn_action {
    struct __yalibc_spawn_action *__next;
    int __kind;
    int __fd;
    int __newfd;
    int __oflag;
    mode_t __mode;
    char __path[1];
};

/* The file actions: the list in the order added, and its last, where the next is linked. */
typedef struct {
    struct __yalibc_spawn_action *__first;
    struct __yalibc_spawn_action *__last;
} posix_spawn_file_actions_t;

/* Records one action at the list's end; 0, or ENOMEM where no memory is left for it. path may be
   a null pointer for a kind that has none. */
int __yalibc_spawn_add(posix_spawn_file_actions_t *file_actions, int kind, int fd, int newfd, int oflag, mode_t mode,
    const char *path);

int posix_spawn(pid_t *restrict pid, const char *restrict path, const posix_spawn_file_actions_t *restrict file_actions,
    const posix_spawnattr_t *restrict attrp, char *const argv[restrict], char *const envp[restrict]);
int posix_spawnp(pid_t *restrict pid, const char *restrict file, const posix_spawn_file_actions_t *restrict file_actions,
    const posix_spawnattr_t *restrict attrp, char *const argv[restrict], char *const envp[restrict]);

int posix_spawn_file_actions_init(posix_spawn_file_actions_t *file_actions);
int posix_spawn_file_actions_destroy(posix_spawn_file_actions_t *file_actions);
int posix_spawn_file_actions_addclose(posix_spawn_file_actions_t *file_actions, int fildes);
int posix_spawn_file_actions_adddup2(posix_spawn_file_actions_t *file_actions, int fildes, int newfildes);
int posix_spawn_file_actions_addopen(posix_spawn_file_actions_t *restrict file_actions, int fildes,
    const char *restrict path, int oflag, mode_t mode);
int posix_spawn_file_actions_addchdir(posix_spawn_file_actions_t *restrict file_actions, const char *restrict path);
int posix_spawn_file_actions_addfchdir(posix_spawn_file_actions_t *file_actions, int fildes);

int posix_spawnattr_init(posix_spawnattr_t *attr);
int posix_spawnattr_destroy(posix_spawnattr_t *attr);
int posix_spawnattr_getflags(const posix_spawnattr_t *restrict attr, short *restrict flags);
int posix_spawnattr_setflags(posix_spawnattr_t *attr, short flags);
int posix_spawnattr_getpgroup(const posix_spawnattr_t *restrict attr, pid_t *restrict pgroup);
int posix_spawnattr_setpgroup(posix_spawnattr_t *attr, pid_t pgroup);
int posix_spawnattr_getschedparam(const posix_spawnattr_t *restrict attr, struct sched_param *restrict schedparam);
int posix_spawnattr_setschedparam(posix_spawnattr_t *restrict attr, const struct sched_param *restrict schedparam);
int posix_spawnattr_getschedpolicy(const posix_spawnattr_t *restrict attr, int *restrict schedpolicy);
int posix_spawnattr_setschedpolicy(posix_spawnattr_t *attr, int schedpolicy);
int posix_spawnattr_getsigdefault(const posix_spawnattr_t *restrict attr, sigset_t *restrict sigdefault);
int posix_spawnattr_setsigdefault(posix_spawnattr_t *restrict attr, const sigset_t *restrict sigdefault);
int posix_spawnattr_getsigmask(const posix_spawnattr_t *restrict attr, sigset_t *restrict sigmask);
int posix_spawnattr_setsigmask(posix_spawnattr_t *restrict attr, const sigset_t *restrict sigmask);

#endif
