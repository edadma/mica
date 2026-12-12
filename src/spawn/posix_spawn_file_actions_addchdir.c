/* posix_spawn_file_actions_addchdir: records "change the working directory to path", keeping its own
   copy of path (POSIX.1-2024). ENOMEM is its one failure. */
#include <spawn.h>

int posix_spawn_file_actions_addchdir(posix_spawn_file_actions_t *restrict file_actions, const char *restrict path)
{
    return __yalibc_spawn_add(file_actions, __YALIBC_SPAWN_CHDIR, 0, 0, 0, 0, path);
}
