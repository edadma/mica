/* pthread_attr_init: makes *attr a thread attributes object of the default values and answers 0
   (POSIX.1-2024): joinable, a guard of one page (sysconf's _SC_PAGESIZE, 256), no stack address and
   a stack size of 0 (PTHREAD_STACK_MIN: no thread is ever given a stack), scheduling inherited,
   SCHED_OTHER at priority 0, system contention scope. */
#include <pthread.h>

int pthread_attr_init(pthread_attr_t *attr)
{
    attr->__detach = PTHREAD_CREATE_JOINABLE;
    attr->__guard = 256;
    attr->__stackaddr = 0;
    attr->__stacksize = 0;
    attr->__inherit = PTHREAD_INHERIT_SCHED;
    attr->__policy = SCHED_OTHER;
    attr->__priority = 0;
    attr->__scope = PTHREAD_SCOPE_SYSTEM;
    return 0;
}
