/* atomic_flag (C17 §7.17.8): ATOMIC_FLAG_INIT makes a flag clear, static or automatic;
   atomic_flag_test_and_set answers whether the flag was set before and leaves it set; atomic_flag_clear
   clears it. Each is a macro and a function (§7.1.4p1) — called here both ways, the function by
   parenthesizing its name — and the explicit forms take every order §7.17.8 allows, consume for clear
   among them. A macro evaluates its object and its order once each. */
#include <stdatomic.h>
#include <stdio.h>

static atomic_flag f = ATOMIC_FLAG_INIT;

#define TEST_AND_SET_ORDERS(X) X(memory_order_relaxed) X(memory_order_consume) X(memory_order_acquire) \
    X(memory_order_release) X(memory_order_acq_rel) X(memory_order_seq_cst)
#define CLEAR_ORDERS(X) X(memory_order_relaxed) X(memory_order_consume) X(memory_order_release) \
    X(memory_order_seq_cst)

#define TAS(o) do { \
        int a = atomic_flag_test_and_set_explicit(&f, o); \
        int b = (atomic_flag_test_and_set_explicit)(&f, o); \
        atomic_flag_clear(&f); \
        int c = (atomic_flag_test_and_set_explicit)(&f, o); \
        int d = atomic_flag_test_and_set_explicit(&f, o); \
        (atomic_flag_clear)(&f); \
        printf("test_and_set %s: %d %d %d %d\n", #o, a, b, c, d); \
    } while (0);

#define CLEAR(o) do { \
        atomic_flag_test_and_set(&f); \
        atomic_flag_clear_explicit(&f, o); \
        int a = atomic_flag_test_and_set(&f); \
        (atomic_flag_clear_explicit)(&f, o); \
        int b = atomic_flag_test_and_set(&f); \
        atomic_flag_clear(&f); \
        printf("clear %s: %d %d\n", #o, a, b); \
    } while (0);

int main(void)
{
    int r1 = atomic_flag_test_and_set(&f);
    int r2 = atomic_flag_test_and_set(&f);
    atomic_flag_clear(&f);
    int r3 = atomic_flag_test_and_set(&f);
    (atomic_flag_clear)(&f);
    int r4 = (atomic_flag_test_and_set)(&f);
    int r5 = (atomic_flag_test_and_set)(&f);
    printf("static: %d %d %d %d %d\n", r1, r2, r3, r4, r5);
    (atomic_flag_clear)(&f);

    TEST_AND_SET_ORDERS(TAS)
    CLEAR_ORDERS(CLEAR)

    atomic_flag g = ATOMIC_FLAG_INIT;
    volatile atomic_flag *vg = &g;
    r1 = atomic_flag_test_and_set(vg);
    r2 = (atomic_flag_test_and_set)(vg);
    printf("automatic, through a volatile pointer: %d %d\n", r1, r2);

    atomic_flag two[2] = { ATOMIC_FLAG_INIT, ATOMIC_FLAG_INIT };
    atomic_flag *p = two;
    int k = 0;
    r1 = atomic_flag_test_and_set_explicit(p++, (k++, memory_order_acquire));
    r2 = atomic_flag_test_and_set(p++);
    atomic_flag_clear_explicit(--p, (k++, memory_order_release));
    r3 = atomic_flag_test_and_set(&two[0]);
    r4 = atomic_flag_test_and_set(&two[1]);
    atomic_flag_clear(--p);
    r5 = atomic_flag_test_and_set(&two[0]);
    printf("once each: %d %d %d %d %d %d %d\n", r1, r2, r3, r4, r5, (int)(p - two), k);
    return 0;
}
