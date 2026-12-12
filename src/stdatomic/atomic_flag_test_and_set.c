/* atomic_flag_test_and_set (C17 §7.17.8.1): object set, answering whether it was set before,
   atomically at memory_order_seq_cst. */
#include <stdatomic.h>

#undef atomic_flag_test_and_set

_Bool atomic_flag_test_and_set(volatile atomic_flag *object)
{
    return __c11_atomic_exchange(&object->__yalibc_set, 1, memory_order_seq_cst);
}
