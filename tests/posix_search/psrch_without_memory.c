// With the heap taken, hcreate answers 0 with ENOMEM, and tsearch NULL with the tree as it was.
#include "test.h"
#include "posix_prelude.h"
#include "tree_prelude.h"
int main(void) {
    posix_tnode *root = NULL;
    tsearch(&v[0], &root, cmp);
    exhaust();
    errno = 0; pd(hcreate(100)); pd(errno == ENOMEM);
    pd(tsearch(&v[1], &root, cmp) == NULL); twalk(root, act); pd(tsearch(&v[0], &root, cmp) == root); nl();
    return 0;
}
