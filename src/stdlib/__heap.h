/* The heap malloc, free, calloc and realloc share (docs/libc.md § Memory allocation): a run of
   blocks from the first malloc's break to __yalibc_heap_end, each a size_t header and its payload. A
   header holds the block's whole size in bytes, itself included, which is always even, and bit 0
   set when the block is in use. */
#ifndef __YALIBC_HEAP_INTERNAL_H
#define __YALIBC_HEAP_INTERNAL_H

#include <stddef.h>

#define __YALIBC_USED ((size_t)1)

/* A header's bytes, which every block's address and size are a multiple of: 2 where size_t is 16
   bits, so every block is even. */
#define __YALIBC_HEAD sizeof(size_t)

/* The size of the block for a request of n bytes: a header and the payload, rounded up to a multiple
   of a header's bytes. */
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
