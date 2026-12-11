/* tdelete: the node of the tree at *rootp whose element compar answers 0 for unlinked and given back
   to free; answers its parent, or rootp itself when it was the root, or NULL when there is no such
   node or rootp is null (POSIX.1-2024 tdelete). A node with one child is replaced by it; one with two
   by its successor, the leftmost node of its right subtree, moved into its place, so every other
   node keeps its element. */
#include <stdlib.h>
#include "__search.h"

void *tdelete(const void *restrict key, posix_tnode **restrict rootp, int (*compar)(const void *, const void *))
{
    struct __yalibc_tnode **p = (struct __yalibc_tnode **)rootp, **s, *parent = NULL, *n, *m;
    int c;

    if (!p)
        return NULL;
    while ((n = *p) != NULL && (c = compar(key, n->key)) != 0) {
        parent = n;
        p = c < 0 ? &n->left : &n->right;
    }
    if (!n)
        return NULL;
    if (!n->left)
        *p = n->right;
    else if (!n->right)
        *p = n->left;
    else {
        for (s = &n->right; (*s)->left; s = &(*s)->left)
            ;
        m = *s;
        *s = m->right;
        m->left = n->left;
        m->right = n->right;
        *p = m;
    }
    free(n);
    return parent ? (void *)parent : (void *)rootp;
}
