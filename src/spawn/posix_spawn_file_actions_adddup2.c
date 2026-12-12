/* posix_spawn_file_actions_adddup2: records "dup2 fildes to newfildes" (POSIX.1-2024). EBADF where
   either is negative — OPEN_MAX is indeterminate, so no descriptor is too large to name — and
   ENOMEM. */
#include <spawn.h>
#include <errno.h>

int posix_spawn_file_actions_adddup2(posix_spawn_file_actions_t *file_actions, int fildes, int newfildes)
{
    if (fildes < 0 || newfildes < 0)
        return EBADF;
    return __yalibc_spawn_add(file_actions, __YALIBC_SPAWN_DUP2, fildes, newfildes, 0, 0, 0);
}
