/* stdatomic.h's definitions (C17 §7.17.1–6): the ten ATOMIC_*_LOCK_FREE macros are 2, read by #if
   (DR 458); memory_order's six enumerators are distinct; each of the 37 atomic types is _Atomic of
   the type its name says, the types of stddef.h, stdint.h and uchar.h included; atomic_is_lock_free
   is true of each and of an atomic struct as wide as a long; kill_dependency answers its operand,
   of its type; ATOMIC_VAR_INIT and ATOMIC_FLAG_INIT initialize a static object; and atomic_init
   sets an atomic struct. */
#include <stdatomic.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <uchar.h>

#if ATOMIC_BOOL_LOCK_FREE == 2 && ATOMIC_CHAR_LOCK_FREE == 2 && ATOMIC_CHAR16_T_LOCK_FREE == 2 && \
    ATOMIC_CHAR32_T_LOCK_FREE == 2 && ATOMIC_WCHAR_T_LOCK_FREE == 2 && ATOMIC_SHORT_LOCK_FREE == 2 && \
    ATOMIC_INT_LOCK_FREE == 2 && ATOMIC_LONG_LOCK_FREE == 2 && ATOMIC_LLONG_LOCK_FREE == 2 && \
    ATOMIC_POINTER_LOCK_FREE == 2
#define ALL_TWO 1
#else
#define ALL_TWO 0
#endif

#ifdef __STDC_NO_ATOMICS__
#define NO_ATOMICS 1
#else
#define NO_ATOMICS 0
#endif

#define TYPES(X) X(atomic_bool, _Bool) X(atomic_char, char) X(atomic_schar, signed char) \
    X(atomic_uchar, unsigned char) X(atomic_short, short) X(atomic_ushort, unsigned short) \
    X(atomic_int, int) X(atomic_uint, unsigned int) X(atomic_long, long) X(atomic_ulong, unsigned long) \
    X(atomic_llong, long long) X(atomic_ullong, unsigned long long) X(atomic_char16_t, char16_t) \
    X(atomic_char32_t, char32_t) X(atomic_wchar_t, wchar_t) X(atomic_int_least8_t, int_least8_t) \
    X(atomic_uint_least8_t, uint_least8_t) X(atomic_int_least16_t, int_least16_t) \
    X(atomic_uint_least16_t, uint_least16_t) X(atomic_int_least32_t, int_least32_t) \
    X(atomic_uint_least32_t, uint_least32_t) X(atomic_int_least64_t, int_least64_t) \
    X(atomic_uint_least64_t, uint_least64_t) X(atomic_int_fast8_t, int_fast8_t) \
    X(atomic_uint_fast8_t, uint_fast8_t) X(atomic_int_fast16_t, int_fast16_t) \
    X(atomic_uint_fast16_t, uint_fast16_t) X(atomic_int_fast32_t, int_fast32_t) \
    X(atomic_uint_fast32_t, uint_fast32_t) X(atomic_int_fast64_t, int_fast64_t) \
    X(atomic_uint_fast64_t, uint_fast64_t) X(atomic_intptr_t, intptr_t) X(atomic_uintptr_t, uintptr_t) \
    X(atomic_size_t, size_t) X(atomic_ptrdiff_t, ptrdiff_t) X(atomic_intmax_t, intmax_t) \
    X(atomic_uintmax_t, uintmax_t)

/* Whether A is _Atomic(T), its size T's, and whether it is lock-free. */
#define SAME(A, T) do { \
        A a; \
        printf("%s: %d %d %d\n", #A, _Generic((A *)0, _Atomic(T) *: 1, default: 0), sizeof(A) == sizeof(T), \
            (int)atomic_is_lock_free(&a)); \
        count++; \
    } while (0);

struct pair { int lo, hi; };

static atomic_int counter = ATOMIC_VAR_INIT(17);
static atomic_flag flag = ATOMIC_FLAG_INIT;
static _Atomic(struct pair) pair;

int main(void)
{
    int count = 0;

    atomic_init(&pair, ((struct pair){ 3, 4 }));

    printf("all ATOMIC_*_LOCK_FREE 2: %d %d\n", ALL_TWO, ATOMIC_POINTER_LOCK_FREE);
    printf("__STDC_NO_ATOMICS__: %d\n", NO_ATOMICS);
    printf("orders: %d %d %d %d %d %d\n", memory_order_relaxed, memory_order_consume, memory_order_acquire,
        memory_order_release, memory_order_acq_rel, memory_order_seq_cst);
    printf("memory_order is an enum of int's size: %d\n", sizeof(memory_order) == sizeof(int));

    TYPES(SAME)
    printf("%d types\n", count);

    struct pair p = atomic_load(&pair);
    printf("struct: %d %d lock-free %d\n", p.lo, p.hi, (int)atomic_is_lock_free(&pair));
    printf("statics: %d %d\n", atomic_load(&counter), atomic_flag_test_and_set(&flag));

    long l = 7;
    printf("kill_dependency: %ld %s\n", kill_dependency(l), _Generic(kill_dependency(l), long: "long",
        default: "other"));
    int *ip = &count;
    printf("kill_dependency of a pointer: %d\n", kill_dependency(ip) == &count);
    return 0;
}
