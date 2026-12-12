/* atomic_signal_fence (C17 §7.17.4.2): a fence between a thread and a signal handler run in it —
   the compiler's ordering alone, no instruction — sequentially consistent for every order but
   memory_order_relaxed, which has no effect. */
#include <stdatomic.h>

#undef atomic_signal_fence

void atomic_signal_fence(memory_order order)
{
    if (order != memory_order_relaxed) __c11_atomic_signal_fence(memory_order_seq_cst);
}
