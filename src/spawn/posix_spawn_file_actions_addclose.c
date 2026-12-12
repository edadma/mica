/* posix_spawn_file_actions_addclose: records "close fildes" (POSIX.1-2024). EBADF for a negative
   fildes — OPEN_MAX is indeterminate, so no descriptor is too large to name — and ENOMEM. */
#include <spawn.h>
#include <errno.h>

int posix_spawn_file_actions_addclose(posix_spawn_file_actions_t *file_actions, int fildes)
{
    if (fildes < 0)
        return EBADF;
    return __yalibc_spawn_add(file_actions, __YALIBC_SPAWN_CLOSE, fildes, 0, 0, 0, 0);
}
