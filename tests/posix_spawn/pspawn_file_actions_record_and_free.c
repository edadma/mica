// The file actions object: posix_spawn_file_actions_init gives an empty list; each add function
// records its action at the end, in the order added, addopen and addchdir keeping their own copy of
// the path (the caller's string is overwritten after and the record is not); a negative descriptor
// is EBADF, returned, and adds nothing; descriptor 0, a large one, a dup2 onto itself and an empty
// path are recorded; with the heap taken every add is ENOMEM and the list is as it was; destroy
// frees the records (an add then finds room again) and leaves the object empty.
#include "test.h"
#include "posix_prelude.h"
#include "fd_prelude.h"
#include <spawn.h>

static int count(const posix_spawn_file_actions_t *fa) {
    const struct __yalibc_spawn_action *a; int n = 0;
    for (a = fa->__first; a; a = a->__next) n++;
    return n;
}

static void show(const posix_spawn_file_actions_t *fa) {
    const struct __yalibc_spawn_action *a;

    for (a = fa->__first; a; a = a->__next) {
        pd(a->__kind); pd(a->__fd); pd(a->__newfd); pd(a->__oflag); pu(a->__mode); ps("'"); ps(a->__path); ps("' ");
    }
    pd(fa->__last ? fa->__last->__kind : 0); eol();
}

int main(void) {
    posix_spawn_file_actions_t fa;
    char path[8] = "/a/b";

    memset(&fa, 0x55, sizeof fa);
    errno = 0;
    pd(posix_spawn_file_actions_init(&fa)); show(&fa);

    pd(posix_spawn_file_actions_addclose(&fa, 3)); pd(posix_spawn_file_actions_adddup2(&fa, 4, 1));
    pd(posix_spawn_file_actions_addopen(&fa, 0, path, 2, 0644)); strcpy(path, "zzz");
    pd(posix_spawn_file_actions_addchdir(&fa, "/tmp")); pd(posix_spawn_file_actions_addfchdir(&fa, 5)); eol();
    show(&fa);

    pd(posix_spawn_file_actions_addclose(&fa, -1)); pd(posix_spawn_file_actions_adddup2(&fa, -1, 1));
    pd(posix_spawn_file_actions_adddup2(&fa, 1, -1)); pd(posix_spawn_file_actions_addopen(&fa, -1, "x", 0, 0));
    pd(posix_spawn_file_actions_addfchdir(&fa, -1)); pd(count(&fa)); eol();

    pd(posix_spawn_file_actions_destroy(&fa)); show(&fa);

    pd(posix_spawn_file_actions_init(&fa)); pd(posix_spawn_file_actions_addclose(&fa, 0));
    pd(posix_spawn_file_actions_adddup2(&fa, 2, 2)); pd(posix_spawn_file_actions_addopen(&fa, 32767, "", 0, 0));
    pd(posix_spawn_file_actions_addchdir(&fa, "")); pd(errno); eol();
    show(&fa);

    exhaust();
    pd(posix_spawn_file_actions_addclose(&fa, 1)); pd(posix_spawn_file_actions_adddup2(&fa, 1, 2));
    pd(posix_spawn_file_actions_addopen(&fa, 1, "p", 0, 0)); pd(posix_spawn_file_actions_addchdir(&fa, "p"));
    pd(posix_spawn_file_actions_addfchdir(&fa, 1)); pd(count(&fa)); eol();

    pd(posix_spawn_file_actions_destroy(&fa)); pd(posix_spawn_file_actions_init(&fa));
    pd(posix_spawn_file_actions_addclose(&fa, 1)); pd(count(&fa)); pd(posix_spawn_file_actions_destroy(&fa)); eol();
    return 0;
}
