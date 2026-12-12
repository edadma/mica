// spawn.h by itself: the seven flags are distinct single bits that fit a short, the two object types,
// mode_t, pid_t, sigset_t and struct sched_param are there, and each of the 23 functions has the
// prototype POSIX.1-2024 gives it (a pointer of that type takes it without a diagnostic).
#include <spawn.h>
#include "test.h"
#include "fd_prelude.h"

static int one_bit(int v) { return v > 0 && (v & (v - 1)) == 0; }

int (*f_spawn)(pid_t *restrict, const char *restrict, const posix_spawn_file_actions_t *restrict,
    const posix_spawnattr_t *restrict, char *const [restrict], char *const [restrict]) = posix_spawn;
int (*f_spawnp)(pid_t *restrict, const char *restrict, const posix_spawn_file_actions_t *restrict,
    const posix_spawnattr_t *restrict, char *const [restrict], char *const [restrict]) = posix_spawnp;
int (*f_addchdir)(posix_spawn_file_actions_t *restrict, const char *restrict) = posix_spawn_file_actions_addchdir;
int (*f_addclose)(posix_spawn_file_actions_t *, int) = posix_spawn_file_actions_addclose;
int (*f_adddup2)(posix_spawn_file_actions_t *, int, int) = posix_spawn_file_actions_adddup2;
int (*f_addfchdir)(posix_spawn_file_actions_t *, int) = posix_spawn_file_actions_addfchdir;
int (*f_addopen)(posix_spawn_file_actions_t *restrict, int, const char *restrict, int, mode_t) =
    posix_spawn_file_actions_addopen;
int (*f_fadestroy)(posix_spawn_file_actions_t *) = posix_spawn_file_actions_destroy;
int (*f_fainit)(posix_spawn_file_actions_t *) = posix_spawn_file_actions_init;
int (*f_destroy)(posix_spawnattr_t *) = posix_spawnattr_destroy;
int (*f_getflags)(const posix_spawnattr_t *restrict, short *restrict) = posix_spawnattr_getflags;
int (*f_getpgroup)(const posix_spawnattr_t *restrict, pid_t *restrict) = posix_spawnattr_getpgroup;
int (*f_getschedparam)(const posix_spawnattr_t *restrict, struct sched_param *restrict) = posix_spawnattr_getschedparam;
int (*f_getschedpolicy)(const posix_spawnattr_t *restrict, int *restrict) = posix_spawnattr_getschedpolicy;
int (*f_getsigdefault)(const posix_spawnattr_t *restrict, sigset_t *restrict) = posix_spawnattr_getsigdefault;
int (*f_getsigmask)(const posix_spawnattr_t *restrict, sigset_t *restrict) = posix_spawnattr_getsigmask;
int (*f_init)(posix_spawnattr_t *) = posix_spawnattr_init;
int (*f_setflags)(posix_spawnattr_t *, short) = posix_spawnattr_setflags;
int (*f_setpgroup)(posix_spawnattr_t *, pid_t) = posix_spawnattr_setpgroup;
int (*f_setschedparam)(posix_spawnattr_t *restrict, const struct sched_param *restrict) = posix_spawnattr_setschedparam;
int (*f_setschedpolicy)(posix_spawnattr_t *, int) = posix_spawnattr_setschedpolicy;
int (*f_setsigdefault)(posix_spawnattr_t *restrict, const sigset_t *restrict) = posix_spawnattr_setsigdefault;
int (*f_setsigmask)(posix_spawnattr_t *restrict, const sigset_t *restrict) = posix_spawnattr_setsigmask;

int main(void) {
    static const short flags[7] = { POSIX_SPAWN_RESETIDS, POSIX_SPAWN_SETPGROUP, POSIX_SPAWN_SETSCHEDPARAM,
        POSIX_SPAWN_SETSCHEDULER, POSIX_SPAWN_SETSID, POSIX_SPAWN_SETSIGDEF, POSIX_SPAWN_SETSIGMASK };
    posix_spawnattr_t attr;
    posix_spawn_file_actions_t fa;
    struct sched_param *param = 0;
    mode_t mode = (mode_t)-1;
    pid_t pid = (pid_t)-1;
    sigset_t set = 0;
    int i, bits = 0, all = 0;

    for (i = 0; i < 7; i++) { bits += one_bit(flags[i]); all |= flags[i]; }
    pd(bits); pd(all); eol();
    pd(mode > 0); pd(pid < 0); pd(set == 0); pd(param == 0); eol();
    pd(sizeof attr > 0); pd(sizeof fa > 0); eol();
    pd(f_spawn && f_spawnp && f_addchdir && f_addclose && f_adddup2 && f_addfchdir && f_addopen && f_fadestroy && f_fainit);
    pd(f_destroy && f_getflags && f_getpgroup && f_getschedparam && f_getschedpolicy && f_getsigdefault && f_getsigmask);
    pd(f_init && f_setflags && f_setpgroup && f_setschedparam && f_setschedpolicy && f_setsigdefault && f_setsigmask); eol();
    return 0;
}
