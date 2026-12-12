/* atomic_flag_test_and_set_explicit (C17 §7.17.8.1): object set, answering whether it was set
   before, atomically and sequentially consistent, which no order is stronger than. */
#include <stdatomic.h>

#undef atomic_flag_test_and_set_explicit

_Bool atomic_flag_test_and_set_explicit(volatile atomic_flag *object, memory_order order)
{
    (void)order;
    return __c11_atomic_exchange(&object->__yalibc_set, 1, memory_order_seq_cst);
}
