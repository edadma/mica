/* thrd_equal: nonzero (1) where thr0 and thr1 identify the same thread, 0 where not (C11 §7.26.5.4). */
#include <threads.h>

int thrd_equal(thrd_t thr0, thrd_t thr1)
{
    return thr0 == thr1;
}
