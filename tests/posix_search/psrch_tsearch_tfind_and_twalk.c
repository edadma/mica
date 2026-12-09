// tsearch builds the tree in the order of insertion and answers the node of an element already there,
// keeping the first pointer; tfind finds without adding; twalk visits a node with children before,
// between and after its subtrees, one with a single child too, and a leaf once, each with its depth,
// the root's 0; null roots and null rootp answer NULL and walk nothing (POSIX.1-2024 tsearch, tfind,
// twalk).
#include "test.h"
#include "posix_prelude.h"
#include "tree_prelude.h"
int main(void) {
    posix_tnode *root = NULL, *r;
    int i, k;
    for (i = 0; i < 8; i++) { r = tsearch(&v[i], &root, cmp); if (el(r) != v[i]) ps("bad "); }
    pd(el(root)); twalk(root, act); nl();
    r = tsearch(&v[10], &root, cmp); pd(*(int **)r == &v[4]); pd(tfind(&v[10], &root, cmp) == r);
    k = 35; pd(el(tfind(&k, &root, cmp))); k = 45; pd(tfind(&k, &root, cmp) == NULL); nl();
    r = NULL; pd(tfind(&k, &r, cmp) == NULL); pd(tfind(&k, NULL, cmp) == NULL); pd(tsearch(&k, NULL, cmp) == NULL); twalk(NULL, act); twalk(r, act); nl();
    r = tsearch(&k, &r, cmp); pd(el(r)); twalk(r, act); nl();
    return 0;
}
