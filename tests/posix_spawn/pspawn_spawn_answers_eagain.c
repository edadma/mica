// posix_spawn and posix_spawnp make no process: each answers EAGAIN as its return value, leaves
// errno and *pid alone, with no objects and with both, with a null pid, and for an empty name; the
// objects handed over are as they were and are destroyed as usual.
#include "test.h"
#include "fd_prelude.h"
#include <spawn.h>
#include <errno.h>

int main(void) {
    pid_t pid = 77;
    char *argv[] = { "prog", "arg", 0 };
    char *envp[] = { "A=b", 0 };
    posix_spawn_file_actions_t fa;
    posix_spawnattr_t at;
    short f = 0;

    errno = 0;
    pd(posix_spawn(&pid, "/bin/prog", 0, 0, argv, envp)); pd(pid); pd(errno);
    pd(posix_spawnp(&pid, "prog", 0, 0, argv, envp)); pd(pid); pd(errno); eol();

    posix_spawn_file_actions_init(&fa); posix_spawn_file_actions_addclose(&fa, 0);
    posix_spawnattr_init(&at); posix_spawnattr_setflags(&at, POSIX_SPAWN_SETSID);
    pd(posix_spawn(0, "/bin/prog", &fa, &at, argv, envp)); pd(posix_spawnp(0, "prog", &fa, &at, argv, envp)); pd(errno);
    posix_spawnattr_getflags(&at, &f); pd(f); pd(fa.__first->__kind);
    pd(posix_spawn_file_actions_destroy(&fa)); pd(posix_spawnattr_destroy(&at)); eol();

    pd(posix_spawn(&pid, "", 0, 0, argv, envp)); pd(posix_spawnp(&pid, "", 0, 0, argv, envp)); pd(pid); pd(errno); eol();
    return 0;
}
