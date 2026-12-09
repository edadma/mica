/* What search.h's members share (docs/libc.md § Search tables): hsearch's one table, and the node of
   the binary search trees, whose first member is the element's pointer, so that a pointer to a node
   is a pointer to that pointer. */
#ifndef __MICA_SEARCH_H
#define __MICA_SEARCH_H

#include <search.h>

/* hcreate's table of __mica_hsize entries, an entry with a null key empty; NULL with size 0 when
   there is none. */
extern ENTRY *__mica_htab;
extern size_t __mica_hsize;

/* A node of tsearch's unbalanced binary search tree: elements comparing less to the left. */
struct __mica_tnode {
    const void *key;
    struct __mica_tnode *left, *right;
};

#endif
