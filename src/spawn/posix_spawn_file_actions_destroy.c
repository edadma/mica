/* posix_spawn_file_actions_destroy: frees every recorded action and leaves the object empty
   (POSIX.1-2024: it may be initialised again). */
#include <spawn.h>
#include <stdlib.h>

int posix_spawn_file_actions_destroy(posix_spawn_file_actions_t *file_actions)
{
    struct __yalibc_spawn_action *a = file_actions->__first, *next;

    while (a) {
        next = a->__next;
        free(a);
        a = next;
    }
    file_actions->__first = 0;
    file_actions->__last = 0;
    return 0;
}
