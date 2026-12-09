/* insque: element put into its queue just after pred, the queue's elements beginning with their
   forward and backward pointers; with a null pred, element starts a linear queue, both its pointers
   null (POSIX.1-2024 insque). */
#include <search.h>
#include <stddef.h>

struct q {
    struct q *next, *prev;
};

void insque(void *element, void *pred)
{
    struct q *e = element, *p = pred;

    if (!p) {
        e->next = e->prev = NULL;
        return;
    }
    e->next = p->next;
    e->prev = p;
    if (p->next)
        p->next->prev = e;
    p->next = e;
}
