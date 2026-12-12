/* pthread_atfork: registers handlers for fork to call before it makes the child and after, in the
   parent and in the child, and answers 0 (POSIX.1-2024). fork makes no process here, so no handler
   would ever be called: none is kept (README.md § Porting: a port with processes replaces it
   together with fork). */
#include <pthread.h>

int pthread_atfork(void (*prepare)(void), void (*parent)(void), void (*child)(void))
{
    (void)prepare;
    (void)parent;
    (void)child;
    return 0;
}
