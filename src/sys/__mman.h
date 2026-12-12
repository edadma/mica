/* What sys/mman.h's functions share: the page, the mappings mmap has given and the search among
   them. */
#ifndef __YALIBC_MMAN_H
#define __YALIBC_MMAN_H

#include <stddef.h>

/* A page's bytes, what sysconf(_SC_PAGESIZE) answers: every mapping begins on a multiple of it and
   is a whole number of them. */
#define __YALIBC_PAGE 256

/* One mapping: its first byte, its length in bytes (whole pages) and the next mapping. */
struct __yalibc_mapping {
    struct __yalibc_mapping *next;
    char *base;
    size_t len;
};

/* The mappings there are, in no order. */
extern struct __yalibc_mapping *__yalibc_mappings;

/* How the len bytes at addr, taken to the end of their last page, lie among the mappings: */
#define __YALIBC_MAP_NONE 0   /* they touch none */
#define __YALIBC_MAP_WHOLE 1  /* they are exactly one mapping */
#define __YALIBC_MAP_WITHIN 2 /* they lie inside one mapping and are less than it */
#define __YALIBC_MAP_ACROSS 3 /* they touch a mapping and reach outside it */

/* Whether an answer says every page of the range is one mapping's. */
#define __YALIBC_MAP_INSIDE(k) ((k) == __YALIBC_MAP_WHOLE || (k) == __YALIBC_MAP_WITHIN)

/* Answers which, and with it, but for __YALIBC_MAP_NONE, *link, the pointer that holds the first
   mapping touched. len is not 0. */
int __yalibc_mapping_find(const void *addr, size_t len, struct __yalibc_mapping ***link);

#endif
