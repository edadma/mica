/* sigprocmask: pthread_sigmask, the one thread's mask being the process's, answering 0 or -1 with
   the error in errno (POSIX.1-2024). */
#include <signal.h>
#include <errno.h>

int sigprocmask(int how, const sigset_t *restrict set, sigset_t *restrict oset)
{
    int e = pthread_sigmask(how, set, oset);

    if (e) {
        errno = e;
        return -1;
    }
    return 0;
}
