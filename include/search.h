/* POSIX.1-2024's search.h (docs/libc.md § Search tables): one hash table, linear search of an
   array, binary search trees and doubly linked queues. Each function is its own member of
   libc.b8a. */
#ifndef _SEARCH_H
#define _SEARCH_H

#include <@CONFIG_HEADER@>

#ifndef __YALIBC_SIZE_T
#define __YALIBC_SIZE_T
typedef @SIZE_TYPE@ size_t;
#endif

typedef struct entry {
    char *key;
    void *data;
} ENTRY;

typedef enum { FIND, ENTER } ACTION;

typedef enum { preorder, postorder, endorder, leaf } VISIT;

/* A tree's node: a pointer to it may be read as a pointer to the element's pointer. */
typedef void posix_tnode;

int hcreate(size_t nel);
void hdestroy(void);
ENTRY *hsearch(ENTRY item, ACTION action);
void insque(void *element, void *pred);
void remque(void *element);
void *lfind(const void *key, const void *base, size_t *nelp, size_t width,
            int (*compar)(const void *, const void *));
void *lsearch(const void *key, void *base, size_t *nelp, size_t width,
              int (*compar)(const void *, const void *));
void *tdelete(const void *restrict key, posix_tnode **restrict rootp,
              int (*compar)(const void *, const void *));
posix_tnode *tfind(const void *key, posix_tnode *const *rootp,
                   int (*compar)(const void *, const void *));
posix_tnode *tsearch(const void *key, posix_tnode **rootp,
                     int (*compar)(const void *, const void *));
void twalk(const posix_tnode *root, void (*action)(const posix_tnode *, VISIT, int));

#endif
