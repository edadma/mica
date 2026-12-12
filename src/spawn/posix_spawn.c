/* posix_spawn: answers EAGAIN and makes no process (POSIX.1-2024: it fails where fork would, and
   fork's EAGAIN is "the system lacked the necessary resources to create another process"; the
   error is its return value, errno is not set, and *pid is left alone). A port with processes
   replaces it (README.md § Porting). */
#include <spawn.h>
#include <errno.h>

int posix_spawn(pid_t *restrict pid, const char *restrict path, const posix_spawn_file_actions_t *restrict file_actions,
    const posix_spawnattr_t *restrict attrp, char *const argv[restrict], char *const envp[restrict])
{
    (void)pid;
    (void)path;
    (void)file_actions;
    (void)attrp;
    (void)argv;
    (void)envp;
    return EAGAIN;
}
