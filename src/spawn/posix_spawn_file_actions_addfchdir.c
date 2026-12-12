/* posix_spawn_file_actions_addfchdir: records "change the working directory to the one fildes has
   open" (POSIX.1-2024). EBADF for a negative fildes, and ENOMEM. */
#include <spawn.h>
#include <errno.h>

int posix_spawn_file_actions_addfchdir(posix_spawn_file_actions_t *file_actions, int fildes)
{
    if (fildes < 0)
        return EBADF;
    return __yalibc_spawn_add(file_actions, __YALIBC_SPAWN_FCHDIR, fildes, 0, 0, 0, 0);
}
