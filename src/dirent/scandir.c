/* scandir: the entries of the directory at dir that sel answers non-zero for — all of them with a
   null sel — each copied to memory from malloc, sorted by compar where that is not null, in an array
   from malloc left at *namelist (POSIX.1-2024 scandir, docs/libc.md § Directories). An entry is
   allocated to its name's length. Answers how many there are, errno as it was — with none, *namelist
   is a null pointer — or -1 with errno set by opendir, by readdir or to ENOMEM, everything freed and
   *namelist untouched. The caller frees each entry and the array. */
#include <dirent.h>
#include <errno.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int scandir(const char *dir, struct dirent ***namelist, int (*sel)(const struct dirent *),
            int (*compar)(const struct dirent **, const struct dirent **))
{
    DIR *d = opendir(dir);
    struct dirent **v = 0, **grown, *e, *c;
    size_t n = 0, cap = 0, len;
    int was = errno, err;

    if (!d)
        return -1;
    for (;;) {
        errno = 0;
        if (!(e = readdir(d)))
            break;
        if (sel && !sel(e))
            continue;
        if (n == cap) {
            cap = cap ? cap * 2 : 8;
            if (!(grown = realloc(v, cap * sizeof *v)))
                break;
            v = grown;
        }
        len = strlen(e->d_name) + 1;
        if (!(c = malloc(offsetof(struct dirent, d_name) + len)))
            break;
        c->d_ino = e->d_ino;
        memcpy(c->d_name, e->d_name, len);
        v[n++] = c;
    }
    err = errno;
    closedir(d);
    if (err) {
        while (n)
            free(v[--n]);
        free(v);
        errno = err;
        return -1;
    }
    errno = was;
    if (compar)
        qsort(v, n, sizeof *v, (int (*)(const void *, const void *))compar);
    *namelist = v;
    return (int)n;
}
