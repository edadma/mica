/* posix_spawnp: answers EAGAIN and makes no process, as posix_spawn does, without searching PATH
   for file (POSIX.1-2024; the error is its return value, errno is not set, and *pid is left
   alone). A port with processes replaces it (README.md § Porting). */
#include <spawn.h>
#include <errno.h>

int posix_spawnp(pid_t *restrict pid, const char *restrict file, const posix_spawn_file_actions_t *restrict file_actions,
    const posix_spawnattr_t *restrict attrp, char *const argv[restrict], char *const envp[restrict])
{
    (void)pid;
    (void)file;
    (void)file_actions;
    (void)attrp;
    (void)argv;
    (void)envp;
    return EAGAIN;
}
