/* The heap malloc, free, calloc and realloc share: a run of
   blocks from the first malloc's break to __yalibc_heap_end, each a header and its payload. A
   header is one unit of the heap, a size_t at its start: the block's whole size in bytes, the header
   included, which is always even, and bit 0 set when the block is in use. Every block's address and
   size are a multiple of the unit, so every payload is too, which makes it aligned for any object
   type. */
#ifndef __YALIBC_HEAP_INTERNAL_H
#define __YALIBC_HEAP_INTERNAL_H

#include <stddef.h>

#define __YALIBC_USED ((size_t)1)

/* The greatest alignment a scalar type has, as the compiler lays a member out: 1 where the target
   aligns nothing. */
struct __yalibc_heap_align {
    char c;
    __yalibc_max_align_t m;
};
#define __YALIBC_ALIGN offsetof(struct __yalibc_heap_align, m)

/* The heap's unit and a header's bytes: a size_t's bytes or the greatest alignment, whichever is
   more. 2 where size_t is 16 bits and nothing is aligned past 2, so every block is even and no
   larger than its size_t header makes it; 8 where size_t is 32 bits and a double is aligned to 8,
   the header's size_t followed by 4 bytes unused. */
#define __YALIBC_HEAD (sizeof(size_t) > __YALIBC_ALIGN ? sizeof(size_t) : __YALIBC_ALIGN)

/* The payload of the block whose header is at h, and the header of the block whose payload is at
   p. */
#define __YALIBC_PAYLOAD(h) ((void *)((char *)(h) + __YALIBC_HEAD))
#define __YALIBC_HEADER(p) ((size_t *)(void *)((char *)(p) - __YALIBC_HEAD))

/* The size of the block for a request of n bytes: a header and the payload, rounded up to a multiple
   of the unit. */
#define __YALIBC_BLOCK(n) (((n) + 2 * __YALIBC_HEAD - 1) & ~(__YALIBC_HEAD - 1))

/* The largest request, whose block's size a size_t still holds: 0xFFFC where size_t is 16 bits, its
   block 0xFFFE bytes. */
#define __YALIBC_MOST ((size_t)-1 - 2 * __YALIBC_HEAD + 1)

/* The block after the one whose header is at h. */
#define __YALIBC_NEXT(h) ((size_t *)((char *)(h) + (*(h) & ~__YALIBC_USED)))

/* The end of the last block, which is the break as malloc last moved it; null before the first
   malloc. */
extern size_t *__yalibc_heap_end;

/* The block at h grown over every free block that follows it; its in-use bit is kept. */
void __yalibc_absorb(size_t *h);

/* The block at h, at least need bytes, cut to need bytes with the rest a free block of its own
   when there is any, and marked in use. */
void __yalibc_take(size_t *h, size_t need);

#endif
