// tdelete answers the deleted node's parent, or rootp for the root, and NULL for an element not there
// or a null rootp: a leaf goes; a node with one child gives way to it; a node with two to its successor,
// the leftmost of its right subtree, whether deep in it or its right child itself; the root with two
// children, so that rootp names the successor; and the last node, leaving the tree empty
// (POSIX.1-2024 tdelete).
#include "test.h"
#include "posix_prelude.h"
#include "tree_prelude.h"
static posix_tnode *root;
static void del(int k) { void *r = tdelete(&k, &root, cmp); if (!r) ps("N "); else if (r == (void *)&root) ps("R "); else pd(el(r)); }
int main(void) {
    int i;
    for (i = 0; i < 8; i++) tsearch(&v[i], &root, cmp);
    del(99); pd(tdelete(&v[0], NULL, cmp) == NULL); del(20); del(30); twalk(root, act); nl();
    del(50); pd(el(root)); twalk(root, act); nl();
    tsearch(&v[8], &root, cmp); tsearch(&v[9], &root, cmp); del(70); twalk(root, act); nl();
    del(60); pd(el(root)); del(65); pd(el(root)); twalk(root, act); nl();
    del(35); del(40); del(80); del(75); pd(root == NULL); del(75); twalk(root, act); nl();
    return 0;
}
