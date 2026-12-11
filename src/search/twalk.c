/* twalk: action called at each node below root, depth first and left to right, with the node, the
   visit and its depth, root's 0: a node with children before its left subtree (preorder), between
   its subtrees (postorder) and after its right one (endorder), a node with none once (leaf). Nothing
   is called for a null root (POSIX.1-2024 twalk). */
#include "__search.h"

static void walk(const struct __yalibc_tnode *n, void (*action)(const posix_tnode *, VISIT, int), int depth)
{
    if (!n->left && !n->right) {
        action(n, leaf, depth);
        return;
    }
    action(n, preorder, depth);
    if (n->left)
        walk(n->left, action, depth + 1);
    action(n, postorder, depth);
    if (n->right)
        walk(n->right, action, depth + 1);
    action(n, endorder, depth);
}

void twalk(const posix_tnode *root, void (*action)(const posix_tnode *, VISIT, int))
{
    if (root)
        walk(root, action, 0);
}
