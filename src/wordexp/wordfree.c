/* wordfree: the memory wordexp left at pwordexp freed — each word and the array (POSIX.1-2024
   wordfree, docs/libc.md § Directories) — and pwordexp left holding no words, so freeing it again
   does nothing. */
#include <wordexp.h>
#include <stdlib.h>

void wordfree(wordexp_t *w)
{
    size_t i;

    if (w->we_wordv) {
        for (i = 0; i < w->we_wordc; i++)
            free(w->we_wordv[w->__we_reserved + i]);
        free(w->we_wordv);
    }
    w->we_wordv = 0;
    w->we_wordc = 0;
}
