// A normal mutex its thread holds deadlocks on a second pthread_mutex_lock: the thread waits, and
// the signals that arrive are handled meanwhile. alarm's first SIGALRM runs its handler, which
// returns, and the wait goes on; the second one's handler leaves by siglongjmp, the only way out.
// The mutex is still held once.
#include <pthread.h>
#include <setjmp.h>
#include <signal.h>
#include <unistd.h>
#include "test.h"
#include "pthread_prelude.h"
static sigjmp_buf env;
static int alarms;
static void on(int sig) {
    if (++alarms < 2) { ps("again "); alarm(1); return; }
    ps("out ");
    siglongjmp(env, sig);
}
int main(void) {
    pthread_mutexattr_t ma;
    pthread_mutex_t m;
    struct sigaction a;
    int r;

    pthread_mutexattr_init(&ma); pthread_mutexattr_settype(&ma, PTHREAD_MUTEX_NORMAL); pthread_mutex_init(&m, &ma);
    en(pthread_mutex_lock(&m));
    memset(&a, 0, sizeof a); a.sa_handler = on; sigemptyset(&a.sa_mask); sigaction(SIGALRM, &a, NULL);
    r = sigsetjmp(env, 1);
    if (r == 0) {
        alarm(1);
        pthread_mutex_lock(&m);
        ps("not reached ");
    }
    pd(r == SIGALRM); pd(alarms); pu(m.__count); pu(m.__owner); en(pthread_mutex_unlock(&m)); en(pthread_mutex_unlock(&m));
    eol();
    return 0;
}
