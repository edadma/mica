// A thread attributes object: pthread_attr_init's defaults (joinable, a guard of 256, scheduling
// inherited, SCHED_OTHER at priority 0, system scope, no stack and a stack size of 0), and each
// attribute's set and get. The detach state, the inheritance and the policy take their own values and
// refuse any other with EINVAL, the object unchanged; the priority must be one of the policy the
// object then holds (0 for SCHED_OTHER, 1 to 32 for SCHED_FIFO and SCHED_RR) and stays when the policy
// changes; the scope is PTHREAD_SCOPE_SYSTEM, PTHREAD_SCOPE_PROCESS being ENOTSUP; every guard size,
// stack size and stack address is taken, pthread_attr_setstack and pthread_attr_setstacksize sharing
// the size. Destroying and making the object again gives the defaults. errno is left alone.
#include <pthread.h>
#include "test.h"
#include "pthread_prelude.h"
int main(void) {
    pthread_attr_t a;
    struct sched_param sp;
    char stack[8];
    size_t z = 9;
    void *p = &a;
    int i = 9;

    memset(&a, 0x55, sizeof a); errno = 0;
    en(pthread_attr_init(&a)); en(pthread_attr_getdetachstate(&a, &i)); pd(i);
    en(pthread_attr_setdetachstate(&a, PTHREAD_CREATE_DETACHED)); en(pthread_attr_getdetachstate(&a, &i)); pd(i);
    en(pthread_attr_setdetachstate(&a, 2)); en(pthread_attr_setdetachstate(&a, -1));
    en(pthread_attr_getdetachstate(&a, &i)); pd(i);
    en(pthread_attr_setdetachstate(&a, PTHREAD_CREATE_JOINABLE)); en(pthread_attr_getdetachstate(&a, &i)); pd(i); eol();

    en(pthread_attr_getguardsize(&a, &z)); pu(z); en(pthread_attr_setguardsize(&a, 0));
    en(pthread_attr_getguardsize(&a, &z)); pu(z); en(pthread_attr_setguardsize(&a, 1000));
    en(pthread_attr_getguardsize(&a, &z)); pu(z); en(pthread_attr_setguardsize(&a, (size_t)-1));
    en(pthread_attr_getguardsize(&a, &z)); pd(z == (size_t)-1); eol();

    i = 9; en(pthread_attr_getinheritsched(&a, &i)); pd(i);
    en(pthread_attr_setinheritsched(&a, PTHREAD_EXPLICIT_SCHED)); en(pthread_attr_getinheritsched(&a, &i)); pd(i);
    en(pthread_attr_setinheritsched(&a, 2)); en(pthread_attr_setinheritsched(&a, -1));
    en(pthread_attr_getinheritsched(&a, &i)); pd(i);
    en(pthread_attr_setinheritsched(&a, PTHREAD_INHERIT_SCHED)); en(pthread_attr_getinheritsched(&a, &i)); pd(i); eol();

    i = 9; en(pthread_attr_getschedpolicy(&a, &i)); pd(i);
    sp.sched_priority = 9; en(pthread_attr_getschedparam(&a, &sp)); pd(sp.sched_priority);
    sp.sched_priority = 1; en(pthread_attr_setschedparam(&a, &sp));
    sp.sched_priority = -1; en(pthread_attr_setschedparam(&a, &sp));
    sp.sched_priority = 0; en(pthread_attr_setschedparam(&a, &sp)); eol();

    en(pthread_attr_setschedpolicy(&a, SCHED_FIFO)); en(pthread_attr_getschedpolicy(&a, &i)); pd(i);
    sp.sched_priority = 0; en(pthread_attr_setschedparam(&a, &sp));
    sp.sched_priority = 1; en(pthread_attr_setschedparam(&a, &sp));
    sp.sched_priority = 32; en(pthread_attr_setschedparam(&a, &sp));
    sp.sched_priority = 33; en(pthread_attr_setschedparam(&a, &sp));
    en(pthread_attr_getschedparam(&a, &sp)); pd(sp.sched_priority); eol();

    en(pthread_attr_setschedpolicy(&a, SCHED_RR)); en(pthread_attr_getschedpolicy(&a, &i)); pd(i);
    sp.sched_priority = 16; en(pthread_attr_setschedparam(&a, &sp));
    en(pthread_attr_setschedpolicy(&a, 3)); en(pthread_attr_setschedpolicy(&a, -1));
    en(pthread_attr_getschedpolicy(&a, &i)); pd(i);
    en(pthread_attr_setschedpolicy(&a, SCHED_OTHER)); en(pthread_attr_getschedparam(&a, &sp)); pd(sp.sched_priority); eol();

    i = 9; en(pthread_attr_getscope(&a, &i)); pd(i); en(pthread_attr_setscope(&a, PTHREAD_SCOPE_SYSTEM));
    en(pthread_attr_setscope(&a, PTHREAD_SCOPE_PROCESS)); en(pthread_attr_setscope(&a, 2));
    en(pthread_attr_setscope(&a, -1)); en(pthread_attr_getscope(&a, &i)); pd(i); eol();

    en(pthread_attr_getstack(&a, &p, &z)); pd(p == NULL); pu(z); z = 9; en(pthread_attr_getstacksize(&a, &z)); pu(z);
    en(pthread_attr_setstack(&a, stack, sizeof stack)); en(pthread_attr_getstack(&a, &p, &z)); pd(p == stack); pu(z);
    en(pthread_attr_setstacksize(&a, 4096)); z = 9; en(pthread_attr_getstacksize(&a, &z)); pu(z);
    en(pthread_attr_getstack(&a, &p, &z)); pd(p == stack); pu(z);
    en(pthread_attr_setstacksize(&a, 0)); en(pthread_attr_setstack(&a, NULL, 0));
    en(pthread_attr_getstack(&a, &p, &z)); pd(p == NULL); pu(z); eol();

    en(pthread_attr_getguardsize(&a, &z)); pd(z == (size_t)-1); en(pthread_attr_destroy(&a)); en(pthread_attr_init(&a));
    en(pthread_attr_getguardsize(&a, &z)); pu(z); en(pthread_attr_getschedpolicy(&a, &i)); pd(i);
    en(pthread_attr_destroy(&a)); pd(errno); eol();
    return 0;
}
