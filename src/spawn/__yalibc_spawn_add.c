/* __yalibc_spawn_add: records one file action at the end of a file actions object's list, with a
   copy of its path (POSIX.1-2024: posix_spawn_file_actions_addopen copies the string), so the
   actions stay in the order they were added. 0, or ENOMEM where malloc has no room, which leaves
   the object as it was. */
#include <spawn.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

int __yalibc_spawn_add(posix_spawn_file_actions_t *file_actions, int kind, int fd, int newfd, int oflag, mode_t mode,
    const char *path)
{
    size_t n = path ? strlen(path) : 0;
    struct __yalibc_spawn_action *a = malloc(offsetof(struct __yalibc_spawn_action, __path) + n + 1);

    if (!a)
        return ENOMEM;
    a->__next = 0;
    a->__kind = kind;
    a->__fd = fd;
    a->__newfd = newfd;
    a->__oflag = oflag;
    a->__mode = mode;
    if (n)
        memcpy(a->__path, path, n);
    a->__path[n] = 0;
    if (file_actions->__last)
        file_actions->__last->__next = a;
    else
        file_actions->__first = a;
    file_actions->__last = a;
    return 0;
}
