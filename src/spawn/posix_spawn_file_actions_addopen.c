/* posix_spawn_file_actions_addopen: records "open path with oflag and mode as fildes", keeping its
   own copy of path (POSIX.1-2024). EBADF for a negative fildes — OPEN_MAX is indeterminate, so no
   descriptor is too large to name — and ENOMEM. */
#include <spawn.h>
#include <errno.h>

int posix_spawn_file_actions_addopen(posix_spawn_file_actions_t *restrict file_actions, int fildes,
    const char *restrict path, int oflag, mode_t mode)
{
    if (fildes < 0)
        return EBADF;
    return __yalibc_spawn_add(file_actions, __YALIBC_SPAWN_OPEN, fildes, 0, oflag, mode, path);
}
