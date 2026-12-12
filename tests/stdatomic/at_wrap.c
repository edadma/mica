/* The fetch operations at the ends of each type (C17 §7.17.7.5p3): on an unsigned type add and sub
   wrap modulo 2^N; on a signed type they are defined too, wrapping in two's complement with no
   undefined result — the maximum plus one is the minimum and the minimum minus one the maximum — and
   the old value is answered either way. or, xor and and act on every bit, the sign bit included. */
#include <limits.h>
#include <stdatomic.h>
#include <stdio.h>

#define UNSIGNED(A, MAX) do { \
        A a = ATOMIC_VAR_INIT(MAX); \
        unsigned long long o1 = atomic_fetch_add(&a, 1); \
        unsigned long long n1 = atomic_load(&a); \
        unsigned long long o2 = atomic_fetch_sub(&a, 2); \
        unsigned long long n2 = atomic_load(&a); \
        unsigned long long o3 = atomic_fetch_add_explicit(&a, MAX, memory_order_relaxed); \
        unsigned long long n3 = atomic_load(&a); \
        printf("%s: %llx %llx %llx %llx %llx %llx\n", #A, o1, n1, o2, n2, o3, n3); \
    } while (0)

#define SIGNED(A, MIN, MAX) do { \
        A a = ATOMIC_VAR_INIT(MAX); \
        long long o1 = atomic_fetch_add(&a, 1); \
        long long n1 = atomic_load(&a); \
        long long o2 = atomic_fetch_sub(&a, 1); \
        long long n2 = atomic_load(&a); \
        atomic_store(&a, MIN); \
        long long o3 = atomic_fetch_add_explicit(&a, -1, memory_order_seq_cst); \
        long long n3 = atomic_load(&a); \
        long long o4 = atomic_fetch_sub_explicit(&a, -1, memory_order_seq_cst); \
        long long n4 = atomic_load(&a); \
        long long o5 = atomic_fetch_xor(&a, -1); \
        long long n5 = atomic_load(&a); \
        long long o6 = atomic_fetch_or(&a, MIN + 1); \
        long long n6 = atomic_load(&a); \
        long long o7 = atomic_fetch_and(&a, MIN); \
        long long n7 = atomic_load(&a); \
        long long x = atomic_exchange(&a, MAX); \
        printf("%s: %lld %lld %lld %lld | %lld %lld %lld %lld | %lld %lld %lld %lld %lld %lld | %lld %lld\n", \
            #A, o1, n1, o2, n2, o3, n3, o4, n4, o5, n5, o6, n6, o7, n7, x, (long long)atomic_load(&a)); \
    } while (0)

int main(void)
{
    UNSIGNED(atomic_uchar, UCHAR_MAX);
    UNSIGNED(atomic_ushort, USHRT_MAX);
    UNSIGNED(atomic_uint, UINT_MAX);
    UNSIGNED(atomic_ulong, ULONG_MAX);
    UNSIGNED(atomic_ullong, ULLONG_MAX);
    SIGNED(atomic_schar, SCHAR_MIN, SCHAR_MAX);
    SIGNED(atomic_short, SHRT_MIN, SHRT_MAX);
    SIGNED(atomic_int, INT_MIN, INT_MAX);
    SIGNED(atomic_long, LONG_MIN, LONG_MAX);
    SIGNED(atomic_llong, LLONG_MIN, LLONG_MAX);
    return 0;
}
