/* tfind: the node of the tree at *rootp whose element compar answers 0 for, the key its first
   argument; NULL when there is none or rootp is null (POSIX.1-2024 tfind). */
#include <stddef.h>
#include "__search.h"

posix_tnode *tfind(const void *key, posix_tnode *const *rootp, int (*compar)(const void *, const void *))
{
    const struct __yalibc_tnode *n;
    int c;

    if (!rootp)
        return NULL;
    for (n = *rootp; n; n = c < 0 ? n->left : n->right)
        if (!(c = compar(key, n->key)))
            return (posix_tnode *)n;
    return NULL;
}
