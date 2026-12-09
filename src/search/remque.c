/* remque: element taken out of its queue, linear or circular, its neighbours joined; its own
   pointers are left as they were (POSIX.1-2024 remque). */
#include <search.h>

struct q {
    struct q *next, *prev;
};

void remque(void *element)
{
    struct q *e = element;

    if (e->next)
        e->next->prev = e->prev;
    if (e->prev)
        e->prev->next = e->next;
}
