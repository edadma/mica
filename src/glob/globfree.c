/* globfree: the memory glob left at pglob freed — each name and the array (POSIX.1-2024 globfree,
   docs/libc.md § Directories) — and pglob left holding no names, so freeing it again does nothing. */
#include <glob.h>
#include <stdlib.h>

void globfree(glob_t *g)
{
    size_t i;

    if (g->gl_pathv) {
        for (i = 0; i < g->gl_pathc; i++)
            free(g->gl_pathv[g->__gl_reserved + i]);
        free(g->gl_pathv);
    }
    g->gl_pathv = 0;
    g->gl_pathc = 0;
}
