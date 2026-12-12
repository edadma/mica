// Named semaphores have no name space: sem_open answers SEM_FAILED with errno ENOSYS, with O_CREAT's
// mode and value or without, and sem_unlink -1 with ENOSYS; sem_close of a semaphore sem_open did not
// open, as none is, answers -1 with EINVAL and leaves it alone. semaphore.h declares each of its 11
// functions with POSIX's type: a pointer of that type takes each one's address, and the program links
// them all.
#include <semaphore.h>
#include <fcntl.h>
#include "test.h"
#include "pthread_prelude.h"
static int n;
#define F(decl, name) do { decl = name; if (p) n++; } while (0)
static void er(int r) { pd(r); en(r ? errno : 0); errno = 0; }
int main(void) {
    sem_t s;
    int v = 99;

    errno = 0;
    sem_init(&s, 0, 1);
    pd(sem_open("/a", 0) == SEM_FAILED); en(errno); errno = 0;
    pd(sem_open("/a", O_CREAT | O_EXCL, 0600, 1u) == SEM_FAILED); en(errno); errno = 0;
    er(sem_unlink("/a")); er(sem_close(&s)); sem_getvalue(&s, &v); pd(v); eol();

    F(int (*p)(sem_t *restrict, clockid_t, const struct timespec *restrict), sem_clockwait);
    F(int (*p)(sem_t *), sem_close);
    F(int (*p)(sem_t *), sem_destroy);
    F(int (*p)(sem_t *restrict, int *restrict), sem_getvalue);
    F(int (*p)(sem_t *, int, unsigned), sem_init);
    F(sem_t *(*p)(const char *, int, ...), sem_open);
    F(int (*p)(sem_t *), sem_post);
    F(int (*p)(sem_t *restrict, const struct timespec *restrict), sem_timedwait);
    F(int (*p)(sem_t *), sem_trywait);
    F(int (*p)(const char *), sem_unlink);
    F(int (*p)(sem_t *), sem_wait);
    pd(n); eol();
    return 0;
}
