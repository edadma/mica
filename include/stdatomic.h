/* Atomics (C17 §7.17, README.md § stdatomic.h). For a compiler with atomic types, which C17
   §6.10.8.3 lets an implementation leave out: one that defines __STDC_NO_ATOMICS__ (b8cc does) need
   not install this header, and Bitty8 does not. The generic functions are macros over the compiler's
   __c11_atomic_* builtins, which take an _Atomic object of any type, step an atomic pointer by
   elements (DR 486), and compare a struct by its representation (DR 431). Every atomic integer and
   pointer type is always lock-free, so each ATOMIC_*_LOCK_FREE is 2, a plain number that #if reads
   (DR 458). The types named here are written in from the target (docs/libc.md § Configuration), so
   that the header declares nothing of stddef.h's, stdint.h's or uchar.h's: char16_t and char32_t are
   uint_least16_t and uint_least32_t (§7.28). */
#ifndef _STDATOMIC_H
#define _STDATOMIC_H

/* The orders of §7.17.3, with the values the builtins take. */
typedef enum {
    memory_order_relaxed = __ATOMIC_RELAXED,
    memory_order_consume = __ATOMIC_CONSUME,
    memory_order_acquire = __ATOMIC_ACQUIRE,
    memory_order_release = __ATOMIC_RELEASE,
    memory_order_acq_rel = __ATOMIC_ACQ_REL,
    memory_order_seq_cst = __ATOMIC_SEQ_CST
} memory_order;

/* y, whose dependency chain ends here (§7.17.3.1); every order is honoured as at least as strong as
   it asks, so nothing tracks a chain. */
#define kill_dependency(y) (y)

#define ATOMIC_BOOL_LOCK_FREE 2
#define ATOMIC_CHAR_LOCK_FREE 2
#define ATOMIC_CHAR16_T_LOCK_FREE 2
#define ATOMIC_CHAR32_T_LOCK_FREE 2
#define ATOMIC_WCHAR_T_LOCK_FREE 2
#define ATOMIC_SHORT_LOCK_FREE 2
#define ATOMIC_INT_LOCK_FREE 2
#define ATOMIC_LONG_LOCK_FREE 2
#define ATOMIC_LLONG_LOCK_FREE 2
#define ATOMIC_POINTER_LOCK_FREE 2

/* An initializer for an atomic object of the value's type (§7.17.2.1); obsolescent (DR 485), an
   atomic object being initialized as any other is. */
#define ATOMIC_VAR_INIT(value) (value)

/* obj's value set to value, not atomically (§7.17.2.2). */
#define atomic_init(obj, value) __c11_atomic_init((obj), (value))

/* The fences of §7.17.4. */
void atomic_thread_fence(memory_order order);
void atomic_signal_fence(memory_order order);
#define atomic_thread_fence(order) __c11_atomic_thread_fence(order)
#define atomic_signal_fence(order) __c11_atomic_signal_fence(order)

/* Whether operations on obj's type are lock-free (§7.17.5.1), by its size: true for every type below,
   and for an atomic struct as the compiler finds it for one of that size. */
#define atomic_is_lock_free(obj) __c11_atomic_is_lock_free(sizeof(*(obj)))

/* The atomic types of §7.17.6. */
typedef _Atomic(_Bool) atomic_bool;
typedef _Atomic(char) atomic_char;
typedef _Atomic(signed char) atomic_schar;
typedef _Atomic(unsigned char) atomic_uchar;
typedef _Atomic(short) atomic_short;
typedef _Atomic(unsigned short) atomic_ushort;
typedef _Atomic(int) atomic_int;
typedef _Atomic(unsigned int) atomic_uint;
typedef _Atomic(long) atomic_long;
typedef _Atomic(unsigned long) atomic_ulong;
typedef _Atomic(long long) atomic_llong;
typedef _Atomic(unsigned long long) atomic_ullong;
typedef _Atomic(@UINT16_TYPE@) atomic_char16_t;
typedef _Atomic(@UINT32_TYPE@) atomic_char32_t;
typedef _Atomic(@WCHAR_TYPE@) atomic_wchar_t;
typedef _Atomic(signed char) atomic_int_least8_t;
typedef _Atomic(unsigned char) atomic_uint_least8_t;
typedef _Atomic(@INT16_TYPE@) atomic_int_least16_t;
typedef _Atomic(@UINT16_TYPE@) atomic_uint_least16_t;
typedef _Atomic(@INT32_TYPE@) atomic_int_least32_t;
typedef _Atomic(@UINT32_TYPE@) atomic_uint_least32_t;
typedef _Atomic(long long) atomic_int_least64_t;
typedef _Atomic(unsigned long long) atomic_uint_least64_t;
typedef _Atomic(signed char) atomic_int_fast8_t;
typedef _Atomic(unsigned char) atomic_uint_fast8_t;
typedef _Atomic(@INT16_TYPE@) atomic_int_fast16_t;
typedef _Atomic(@UINT16_TYPE@) atomic_uint_fast16_t;
typedef _Atomic(@INT32_TYPE@) atomic_int_fast32_t;
typedef _Atomic(@UINT32_TYPE@) atomic_uint_fast32_t;
typedef _Atomic(long long) atomic_int_fast64_t;
typedef _Atomic(unsigned long long) atomic_uint_fast64_t;
typedef _Atomic(@INTPTR_TYPE@) atomic_intptr_t;
typedef _Atomic(@UINTPTR_TYPE@) atomic_uintptr_t;
typedef _Atomic(@SIZE_TYPE@) atomic_size_t;
typedef _Atomic(@PTRDIFF_TYPE@) atomic_ptrdiff_t;
typedef _Atomic(long long) atomic_intmax_t;
typedef _Atomic(unsigned long long) atomic_uintmax_t;

/* The operations of §7.17.7 on an atomic object of any type; a plain form is its explicit form at
   memory_order_seq_cst. A compare-exchange compares and copies representations (DR 431) and on
   failure writes obj's value to *expected; the weak form may fail spuriously (§7.17.7.4p4). The fetch
   operations answer obj's old value; on a signed type they wrap in two's complement, and on a pointer
   they step by elements (§7.17.7.5p3). */
#define atomic_store_explicit(obj, desired, order) __c11_atomic_store((obj), (desired), (order))
#define atomic_store(obj, desired) atomic_store_explicit((obj), (desired), memory_order_seq_cst)
#define atomic_load_explicit(obj, order) __c11_atomic_load((obj), (order))
#define atomic_load(obj) atomic_load_explicit((obj), memory_order_seq_cst)
#define atomic_exchange_explicit(obj, desired, order) __c11_atomic_exchange((obj), (desired), (order))
#define atomic_exchange(obj, desired) atomic_exchange_explicit((obj), (desired), memory_order_seq_cst)
#define atomic_compare_exchange_strong_explicit(obj, expected, desired, success, failure) \
    __c11_atomic_compare_exchange_strong((obj), (expected), (desired), (success), (failure))
#define atomic_compare_exchange_strong(obj, expected, desired) \
    atomic_compare_exchange_strong_explicit((obj), (expected), (desired), memory_order_seq_cst, \
        memory_order_seq_cst)
#define atomic_compare_exchange_weak_explicit(obj, expected, desired, success, failure) \
    __c11_atomic_compare_exchange_weak((obj), (expected), (desired), (success), (failure))
#define atomic_compare_exchange_weak(obj, expected, desired) \
    atomic_compare_exchange_weak_explicit((obj), (expected), (desired), memory_order_seq_cst, \
        memory_order_seq_cst)
#define atomic_fetch_add_explicit(obj, operand, order) __c11_atomic_fetch_add((obj), (operand), (order))
#define atomic_fetch_add(obj, operand) atomic_fetch_add_explicit((obj), (operand), memory_order_seq_cst)
#define atomic_fetch_sub_explicit(obj, operand, order) __c11_atomic_fetch_sub((obj), (operand), (order))
#define atomic_fetch_sub(obj, operand) atomic_fetch_sub_explicit((obj), (operand), memory_order_seq_cst)
#define atomic_fetch_or_explicit(obj, operand, order) __c11_atomic_fetch_or((obj), (operand), (order))
#define atomic_fetch_or(obj, operand) atomic_fetch_or_explicit((obj), (operand), memory_order_seq_cst)
#define atomic_fetch_xor_explicit(obj, operand, order) __c11_atomic_fetch_xor((obj), (operand), (order))
#define atomic_fetch_xor(obj, operand) atomic_fetch_xor_explicit((obj), (operand), memory_order_seq_cst)
#define atomic_fetch_and_explicit(obj, operand, order) __c11_atomic_fetch_and((obj), (operand), (order))
#define atomic_fetch_and(obj, operand) atomic_fetch_and_explicit((obj), (operand), memory_order_seq_cst)

/* The lock-free flag of §7.17.8, clear when ATOMIC_FLAG_INIT initializes it. */
typedef struct {
    _Atomic(_Bool) __yalibc_set;
} atomic_flag;

#define ATOMIC_FLAG_INIT { 0 }

/* Each is a function (§7.1.4p1), and a macro doing what it does in place. Each is sequentially
   consistent whatever order it is given, which is never weaker than asked — so clear's
   memory_order_consume, which §7.17.8.2p2 allows and a store does not take, needs nothing of its own. */
_Bool atomic_flag_test_and_set(volatile atomic_flag *object);
_Bool atomic_flag_test_and_set_explicit(volatile atomic_flag *object, memory_order order);
void atomic_flag_clear(volatile atomic_flag *object);
void atomic_flag_clear_explicit(volatile atomic_flag *object, memory_order order);
#define atomic_flag_test_and_set(object) __c11_atomic_exchange(&(object)->__yalibc_set, 1, memory_order_seq_cst)
#define atomic_flag_test_and_set_explicit(object, order) ((void)(order), atomic_flag_test_and_set(object))
#define atomic_flag_clear(object) __c11_atomic_store(&(object)->__yalibc_set, 0, memory_order_seq_cst)
#define atomic_flag_clear_explicit(object, order) ((void)(order), atomic_flag_clear(object))

#endif
