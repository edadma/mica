/* tsearch: the node of the tree at *rootp whose element compar answers 0 for, the key its first
   argument; when there is none, a node from malloc holding key put where the search ended, a leaf,
   and answered. NULL when rootp is null or there is no memory for the node (POSIX.1-2024 tsearch).
   The tree is not balanced: its shape is the order of insertion. */
#include <stdlib.h>
#include "__search.h"

posix_tnode *tsearch(const void *key, posix_tnode **rootp, int (*compar)(const void *, const void *))
{
    struct __yalibc_tnode **p = (struct __yalibc_tnode **)rootp, *n;
    int c;

    if (!p)
        return NULL;
    while (*p) {
        if (!(c = compar(key, (*p)->key)))
            return *p;
        p = c < 0 ? &(*p)->left : &(*p)->right;
    }
    if (!(n = malloc(sizeof *n)))
        return NULL;
    n->key = key;
    n->left = n->right = NULL;
    return *p = n;
}
