/* posix_spawn_file_actions_init: an object holding no action (POSIX.1-2024). It allocates nothing,
   so it never fails. */
#include <spawn.h>

int posix_spawn_file_actions_init(posix_spawn_file_actions_t *file_actions)
{
    file_actions->__first = 0;
    file_actions->__last = 0;
    return 0;
}
