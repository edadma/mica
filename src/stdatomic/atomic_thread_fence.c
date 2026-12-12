/* atomic_thread_fence (C17 §7.17.4.1): a fence among threads, sequentially consistent for every
   order but memory_order_relaxed, which has no effect (§7.17.4.1p2). */
#include <stdatomic.h>

#undef atomic_thread_fence

void atomic_thread_fence(memory_order order)
{
    if (order != memory_order_relaxed) __c11_atomic_thread_fence(memory_order_seq_cst);
}
