/* Every generic function of stdatomic.h on every atomic type of §7.17.6, each plain and explicit
   (C17 §7.17.2.2, §7.17.7.1–5): atomic_init, store and load, exchange answering the old value, a
   strong compare-exchange that succeeds and one that fails and writes the value it found to
   *expected (§7.17.7.4p2), the weak form failing on a mismatch and succeeding in a loop, and each
   fetch operation answering the old value and leaving the new. atomic_bool has no fetch operations
   (§7.17.7.5p1), so it takes the rest alone. One thread: what each operation does, not how it orders
   against another. */
#include <stdatomic.h>
#include <stdio.h>

#define TYPES(X) X(atomic_char, char) X(atomic_schar, signed char) X(atomic_uchar, unsigned char) \
    X(atomic_short, short) X(atomic_ushort, unsigned short) X(atomic_int, int) X(atomic_uint, unsigned) \
    X(atomic_long, long) X(atomic_ulong, unsigned long) X(atomic_llong, long long) \
    X(atomic_ullong, unsigned long long) X(atomic_char16_t, unsigned short) \
    X(atomic_char32_t, unsigned) X(atomic_wchar_t, int) X(atomic_int_least8_t, signed char) \
    X(atomic_uint_least8_t, unsigned char) X(atomic_int_least16_t, short) \
    X(atomic_uint_least16_t, unsigned short) X(atomic_int_least32_t, int) \
    X(atomic_uint_least32_t, unsigned) X(atomic_int_least64_t, long long) \
    X(atomic_uint_least64_t, unsigned long long) X(atomic_int_fast8_t, signed char) \
    X(atomic_uint_fast8_t, unsigned char) X(atomic_int_fast16_t, short) \
    X(atomic_uint_fast16_t, unsigned short) X(atomic_int_fast32_t, int) \
    X(atomic_uint_fast32_t, unsigned) X(atomic_int_fast64_t, long long) \
    X(atomic_uint_fast64_t, unsigned long long) X(atomic_intptr_t, long) X(atomic_uintptr_t, unsigned long) \
    X(atomic_size_t, unsigned long) X(atomic_ptrdiff_t, long) X(atomic_intmax_t, long long) \
    X(atomic_uintmax_t, unsigned long long)

#define CHECK(A, T) \
    static void check_##A(void) \
    { \
        long long v[24]; \
        int n = 0; \
        A a = ATOMIC_VAR_INIT((T)5); \
        v[n++] = atomic_load(&a); \
        atomic_init(&a, (T)10); \
        v[n++] = atomic_load_explicit(&a, memory_order_relaxed); \
        atomic_store(&a, (T)20); \
        v[n++] = atomic_load(&a); \
        atomic_store_explicit(&a, (T)21, memory_order_release); \
        v[n++] = atomic_load_explicit(&a, memory_order_acquire); \
        v[n++] = atomic_exchange(&a, (T)30); \
        v[n++] = atomic_exchange_explicit(&a, (T)31, memory_order_acq_rel); \
        T e = 31; \
        v[n++] = atomic_compare_exchange_strong(&a, &e, (T)40); \
        v[n++] = e; \
        e = 39; \
        v[n++] = atomic_compare_exchange_strong(&a, &e, (T)50); \
        v[n++] = e; \
        e = 40; \
        v[n++] = atomic_compare_exchange_strong_explicit(&a, &e, (T)41, memory_order_acq_rel, \
            memory_order_acquire); \
        e = 0; \
        v[n++] = atomic_compare_exchange_weak(&a, &e, (T)42); \
        v[n++] = e; \
        while (!atomic_compare_exchange_weak(&a, &e, (T)42)) {} \
        e = 3; \
        v[n++] = atomic_compare_exchange_weak_explicit(&a, &e, (T)43, memory_order_seq_cst, \
            memory_order_relaxed); \
        v[n++] = e; \
        while (!atomic_compare_exchange_weak_explicit(&a, &e, (T)12, memory_order_release, \
            memory_order_relaxed)) {} \
        v[n++] = atomic_fetch_add(&a, 3); \
        v[n++] = atomic_fetch_add_explicit(&a, 1, memory_order_relaxed); \
        v[n++] = atomic_fetch_sub(&a, 6); \
        v[n++] = atomic_fetch_sub_explicit(&a, 2, memory_order_release); \
        v[n++] = atomic_fetch_or(&a, 3); \
        v[n++] = atomic_fetch_or_explicit(&a, 6, memory_order_acquire); \
        v[n++] = atomic_fetch_xor(&a, 5); \
        v[n++] = atomic_fetch_xor_explicit(&a, 2, memory_order_consume); \
        v[n++] = atomic_fetch_and(&a, 12); \
        printf("%s:", #A); \
        for (int i = 0; i < n; i++) printf(" %lld", v[i]); \
        printf(" | %lld", (long long)atomic_fetch_and_explicit(&a, 3, memory_order_seq_cst)); \
        printf(" %lld\n", (long long)atomic_load(&a)); \
    }

TYPES(CHECK)

#define CALL(A, T) check_##A();

int main(void)
{
    atomic_bool b = ATOMIC_VAR_INIT(1);
    _Bool e, r;

    printf("atomic_bool: %d", atomic_load(&b));
    atomic_init(&b, 0);
    printf(" %d", atomic_load_explicit(&b, memory_order_seq_cst));
    atomic_store(&b, 1);
    printf(" %d", atomic_load(&b));
    atomic_store_explicit(&b, 0, memory_order_relaxed);
    printf(" %d", atomic_exchange(&b, 1));
    printf(" %d", atomic_exchange_explicit(&b, 1, memory_order_acquire));
    e = 0;
    r = atomic_compare_exchange_strong(&b, &e, 0);
    printf(" %d %d", r, e);
    r = atomic_compare_exchange_strong(&b, &e, 0);
    printf(" %d %d", r, e);
    e = 0;
    while (!atomic_compare_exchange_weak(&b, &e, 1)) {}
    printf(" %d", atomic_load(&b));
    e = 1;
    while (!atomic_compare_exchange_weak_explicit(&b, &e, 0, memory_order_acq_rel, memory_order_acquire)) {}
    printf(" %d", atomic_load(&b));
    e = 0;
    printf(" %d\n", atomic_compare_exchange_strong_explicit(&b, &e, 1, memory_order_relaxed, memory_order_relaxed));

    TYPES(CALL)
    return 0;
}
