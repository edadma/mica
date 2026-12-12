/* Atomic pointers and structs (C17 §7.17.7): atomic_fetch_add and atomic_fetch_sub on an atomic
   pointer step by elements of the pointed-to type, as + and - do (§7.17.7.5p3, DR 486); exchange
   and compare-exchange take pointers; and a compare-exchange on a struct, or on a float, compares
   representations, not values (DR 431, §7.17.7.4p4's note): -0.0 does not match 0.0, a NaN matches
   the same NaN, and a failure writes the found representation to *expected whole. Load, store and
   exchange copy a struct whole. */
#include <stdatomic.h>
#include <stdio.h>

/* A struct of three bytes, for stepping; the structs compared have no padding, so their
   representations are their members'. */
struct three { char c[3]; };
struct four { char c[4]; };
struct mixed { float f; int i; };

union bits { float f; unsigned u; };

static unsigned bits_of(float f)
{
    union bits b;
    b.f = f;
    return b.u;
}

static float float_of(unsigned u)
{
    union bits b;
    b.u = u;
    return b.f;
}

int main(void)
{
    int ints[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };
    double doubles[4] = { 0.5, 1.5, 2.5, 3.5 };
    struct three threes[5];

    _Atomic(int *) pi = ATOMIC_VAR_INIT(ints);
    int *old = atomic_fetch_add(&pi, 3);
    printf("int: %d %d", (int)(old - ints), *atomic_load(&pi));
    old = atomic_fetch_sub_explicit(&pi, 2, memory_order_relaxed);
    printf(" %d %d", (int)(old - ints), *atomic_load(&pi));
    old = atomic_fetch_add_explicit(&pi, -1, memory_order_acq_rel);
    printf(" %d %d\n", (int)(old - ints), (int)(atomic_load(&pi) - ints));

    _Atomic(double *) pd = ATOMIC_VAR_INIT(doubles);
    atomic_fetch_add(&pd, 3);
    double *dp = atomic_fetch_sub(&pd, 1);
    printf("double: %.1f %.1f %d\n", *dp, *atomic_load(&pd), (int)((char *)atomic_load(&pd) - (char *)doubles));

    _Atomic(struct three *) pt = ATOMIC_VAR_INIT(threes);
    atomic_fetch_add(&pt, 4);
    printf("three: %d\n", (int)((char *)atomic_load(&pt) - (char *)threes));

    int *e = ints;
    int r = atomic_compare_exchange_strong(&pi, &e, &ints[7]);
    printf("pointer cas: %d %d", r, (int)(e - ints));
    r = atomic_compare_exchange_strong(&pi, &e, &ints[7]);
    printf(" %d %d", r, *atomic_load(&pi));
    old = atomic_exchange(&pi, &ints[2]);
    printf(" %d %d\n", *old, *atomic_load(&pi));

    _Atomic(struct four) t;
    atomic_init(&t, ((struct four){ { 'a', 'b', 'c', 'd' } }));
    struct four te = { { 'a', 'b', 'c', 'x' } };
    r = atomic_compare_exchange_strong(&t, &te, ((struct four){ { 'w', 'x', 'y', 'z' } }));
    printf("four cas: %d %c%c%c%c", r, te.c[0], te.c[1], te.c[2], te.c[3]);
    r = atomic_compare_exchange_strong(&t, &te, ((struct four){ { 'w', 'x', 'y', 'z' } }));
    struct four tl = atomic_load(&t);
    printf(" %d %c%c%c%c\n", r, tl.c[0], tl.c[1], tl.c[2], tl.c[3]);

    _Atomic(struct mixed) m;
    atomic_init(&m, ((struct mixed){ -0.0f, 1 }));
    struct mixed me = { 0.0f, 1 };
    r = atomic_compare_exchange_strong(&m, &me, ((struct mixed){ 2.0f, 2 }));
    printf("-0.0 against 0.0: %d %08x %d\n", r, bits_of(me.f), me.i);
    r = atomic_compare_exchange_strong(&m, &me, ((struct mixed){ float_of(0x7FC00001u), 3 }));
    struct mixed ml = atomic_load(&m);
    printf("against -0.0 itself: %d %08x %d\n", r, bits_of(ml.f), ml.i);
    me = (struct mixed){ float_of(0x7FC00001u), 3 };
    r = atomic_compare_exchange_strong(&m, &me, ((struct mixed){ 4.0f, 4 }));
    ml = atomic_load(&m);
    printf("a NaN against itself: %d %.1f %d\n", r, ml.f, ml.i);
    me = atomic_exchange(&m, ((struct mixed){ 5.0f, 5 }));
    atomic_store(&m, ((struct mixed){ 6.0f, 6 }));
    ml = atomic_load_explicit(&m, memory_order_acquire);
    printf("struct exchange, store, load: %.1f %d %.1f %d\n", me.f, me.i, ml.f, ml.i);

    _Atomic(float) f = ATOMIC_VAR_INIT(float_of(0x7FC00002u));
    float fe = float_of(0x7FC00002u);
    r = atomic_compare_exchange_strong(&f, &fe, 1.0f);
    float fe2 = 0.0f;
    atomic_store(&f, -0.0f);
    int r2 = atomic_compare_exchange_strong(&f, &fe2, 3.0f);
    printf("float: %d %08x %d %08x\n", r, bits_of(fe), r2, bits_of(fe2));
    return 0;
}
