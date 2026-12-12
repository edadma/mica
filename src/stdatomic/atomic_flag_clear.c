/* atomic_flag_clear (C17 §7.17.8.2): object cleared, atomically at memory_order_seq_cst. */
#include <stdatomic.h>

#undef atomic_flag_clear

void atomic_flag_clear(volatile atomic_flag *object)
{
    __c11_atomic_store(&object->__yalibc_set, 0, memory_order_seq_cst);
}
