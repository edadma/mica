/* malloc: room for n bytes, first fit among the heap's free blocks, the heap grown through the _sbrk
   stub when none fits; NULL with errno ENOMEM when the break cannot move (C99 §7.20.3.3).
malloc(0) answers a block with no room, a pointer of its own. */
#include <stdlib.h>
#include <errno.h>
#include "__port.h"
#include "__heap.h"

/* The unit is a power of two, which the rounding masks need, and so a multiple of a header's
   alignment and of every scalar type's. */
typedef char __yalibc_heap_unit_is_a_power_of_two[__YALIBC_HEAD & (__YALIBC_HEAD - 1) ? -1 : 1];
typedef char __yalibc_heap_unit_holds_a_header[__YALIBC_HEAD % sizeof(size_t) ? -1 : 1];
typedef char __yalibc_heap_unit_is_aligned[__YALIBC_HEAD % __YALIBC_ALIGN ? -1 : 1];
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Static_assert(__YALIBC_HEAD % _Alignof(max_align_t) == 0, "a payload is aligned for any object type");
_Static_assert(__YALIBC_HEAD % _Alignof(size_t) == 0, "a header is aligned");
#endif

size_t *__yalibc_heap_end;

/* The first block's header. */
static size_t *heap_start;

void __yalibc_absorb(size_t *h)
{
    size_t *n;

    while ((n = __YALIBC_NEXT(h)) != __yalibc_heap_end && !(*n & __YALIBC_USED))
        *h += *n;
}

void __yalibc_take(size_t *h, size_t need)
{
    size_t rest = (*h & ~__YALIBC_USED) - need;

    if (rest) {
        *(size_t *)((char *)h + need) = rest;
        *h = need;
    }
    *h |= __YALIBC_USED;
}

/* The break moved up by incr bytes, all of it or none. _sbrk takes an int, so a move past 0x7FFF
   is several, those made undone when one is refused. */
static int grow(size_t incr)
{
    size_t done = 0, step;

    while (done < incr) {
        step = incr - done > 0x7FFF ? 0x7FFF : incr - done;
        if (_sbrk((int)step) == (void *)-1) {
            while (done) {
                step = done > 0x7FFF ? 0x7FFF : done;
                _sbrk(-(int)step);
                done -= step;
            }
            return 0;
        }
        done += step;
    }
    return 1;
}

void *malloc(size_t n)
{
    size_t need, *h, *top = NULL;

    if (n > __YALIBC_MOST) {
        errno = ENOMEM;
        return NULL;
    }
    need = __YALIBC_BLOCK(n);

    if (!__yalibc_heap_end) {
        char *b = _sbrk(0);
        size_t gap = (0 - (size_t)b) & (__YALIBC_HEAD - 1);

        if (gap) {
            if (_sbrk((int)gap) == (void *)-1)
                return NULL;
            b += gap;
        }
        heap_start = __yalibc_heap_end = (size_t *)b;
    }

    /* After the walk, top is the last block when it is free: it has absorbed every free block
       after it, so it ends at the break. */
    for (h = heap_start; h != __yalibc_heap_end; h = __YALIBC_NEXT(h)) {
        top = NULL;
        if (!(*h & __YALIBC_USED)) {
            __yalibc_absorb(h);
            if (*h >= need) {
                __yalibc_take(h, need);
                return __YALIBC_PAYLOAD(h);
            }
            top = h;
        }
    }

    if (!top)
        top = __yalibc_heap_end;
    if (!grow(need - (top == __yalibc_heap_end ? 0 : *top)))
        return NULL;
    *top = need | __YALIBC_USED;
    __yalibc_heap_end = (size_t *)((char *)top + need);
    return __YALIBC_PAYLOAD(top);
}
