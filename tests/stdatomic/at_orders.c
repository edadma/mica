/* Every memory_order each operation takes (C17 §7.17.3, §7.17.4, §7.17.7): both fences, as macro
   and as function, at all six; exchange and every fetch operation at all six; load at the four that
   are not release or acq_rel (§7.17.7.2p2); store at the three that are not consume, acquire or
   acq_rel (§7.17.7.1p2); and a compare-exchange, strong and weak, at every success order with each
   failure order that is not release or acq_rel and no stronger than it (§7.17.7.4p2). One thread: each gives the value it would at
   memory_order_seq_cst. */
#include <stdatomic.h>
#include <stdio.h>

#define ALL(X) X(memory_order_relaxed) X(memory_order_consume) X(memory_order_acquire) \
    X(memory_order_release) X(memory_order_acq_rel) X(memory_order_seq_cst)
#define LOADS(X) X(memory_order_relaxed) X(memory_order_consume) X(memory_order_acquire) \
    X(memory_order_seq_cst)
#define STORES(X) X(memory_order_relaxed) X(memory_order_release) X(memory_order_seq_cst)

static atomic_int a = ATOMIC_VAR_INIT(0);

/* The operations taking any order, at o; each line is the values they answered and a's last. */
#define ANY(o) do { \
        atomic_thread_fence(o); \
        atomic_signal_fence(o); \
        (atomic_thread_fence)(o); \
        (atomic_signal_fence)(o); \
        atomic_store(&a, 1); \
        int x = atomic_exchange_explicit(&a, 2, o); \
        int fa = atomic_fetch_add_explicit(&a, 10, o); \
        int fs = atomic_fetch_sub_explicit(&a, 4, o); \
        int fo = atomic_fetch_or_explicit(&a, 1, o); \
        int fx = atomic_fetch_xor_explicit(&a, 3, o); \
        int fn = atomic_fetch_and_explicit(&a, 6, o); \
        printf("%s: %d %d %d %d %d %d %d\n", #o, x, fa, fs, fo, fx, fn, atomic_load(&a)); \
    } while (0);

#define LOAD(o) do { \
        atomic_store(&a, 100 + o); \
        printf("load %s: %d\n", #o, atomic_load_explicit(&a, o)); \
    } while (0);

#define STORE(o) do { \
        atomic_store_explicit(&a, 200 + o, o); \
        printf("store %s: %d\n", #o, atomic_load(&a)); \
    } while (0);

/* A strong and a weak compare-exchange at success order s and failure order f: each fails once,
   writing a's value to e, then succeeds. */
#define CAS(s, f) do { \
        int e = -1, r1, r2, r3; \
        atomic_store(&a, 7); \
        r1 = atomic_compare_exchange_strong_explicit(&a, &e, 8, s, f); \
        r2 = atomic_compare_exchange_strong_explicit(&a, &e, 9, s, f); \
        e = -1; \
        r3 = atomic_compare_exchange_weak_explicit(&a, &e, 10, s, f); \
        while (!atomic_compare_exchange_weak_explicit(&a, &e, 11, s, f)) {} \
        line(#s, #f, r1, r2, r3, e, atomic_load(&a)); \
    } while (0);

static void line(const char *s, const char *f, int r1, int r2, int r3, int e, int v)
{
    printf("cas %s %s: %d %d %d %d %d\n", s, f, r1, r2, r3, e, v);
}

int main(void)
{
    ALL(ANY)
    LOADS(LOAD)
    STORES(STORE)
    CAS(memory_order_relaxed, memory_order_relaxed)
    CAS(memory_order_consume, memory_order_relaxed)
    CAS(memory_order_consume, memory_order_consume)
    CAS(memory_order_acquire, memory_order_relaxed)
    CAS(memory_order_acquire, memory_order_consume)
    CAS(memory_order_acquire, memory_order_acquire)
    CAS(memory_order_release, memory_order_relaxed)
    CAS(memory_order_acq_rel, memory_order_relaxed)
    CAS(memory_order_acq_rel, memory_order_consume)
    CAS(memory_order_acq_rel, memory_order_acquire)
    CAS(memory_order_seq_cst, memory_order_relaxed)
    CAS(memory_order_seq_cst, memory_order_consume)
    CAS(memory_order_seq_cst, memory_order_acquire)
    CAS(memory_order_seq_cst, memory_order_seq_cst)
    return 0;
}
