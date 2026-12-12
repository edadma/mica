/* atomic_flag_clear_explicit (C17 §7.17.8.2): object cleared, atomically and sequentially
   consistent, which no order is stronger than. */
#include <stdatomic.h>

#undef atomic_flag_clear_explicit

void atomic_flag_clear_explicit(volatile atomic_flag *object, memory_order order)
{
    (void)order;
    __c11_atomic_store(&object->__yalibc_set, 0, memory_order_seq_cst);
}
