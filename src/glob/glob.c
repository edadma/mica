/* glob: the path names of the files that match pattern, a shell pattern taken a component at a time
   (POSIX.1-2024 glob, docs/libc.md § Directories). A component with none of * ? [ is taken as
   written, its backslashes removed, and only the whole path is asked for (lstat); one with any is
   matched by fnmatch against every entry of the directory before it, read with opendir and readdir, a
   leading period matched only by a period. A slash is matched by a slash alone; a pattern ending in
   one matches directories only. Names are left at pglob->gl_pathv, a null pointer after the last,
   gl_pathc counting them, each and the array from malloc, for globfree.

   flags: GLOB_APPEND adds to what an earlier call left; GLOB_DOOFFS leaves gl_offs null pointers
   first; GLOB_MARK ends each directory's name in a slash; GLOB_NOCHECK answers the pattern itself
   where nothing matches; GLOB_NOESCAPE takes a backslash as itself; GLOB_NOSORT leaves the names in
   the order found, otherwise this call's are sorted as strcoll orders them. A directory that cannot
   be opened or read is passed over, unless errfunc, given its path and the error number, answers
   non-zero or GLOB_ERR is set; a name that is no directory or is not there is not such a failure.

   Answers 0; GLOB_NOMATCH where nothing matched; GLOB_ABORTED where a directory's failure stopped
   it; GLOB_NOSPACE where memory ran out; the names found until then are left. errno is as it was.
   A path past PATH_MAX - 1 characters names no file and is passed over.

   A directory is a file whose status says so, or one stat answers EISDIR for, as the core's does.
   Over the core's posix_getdents no directory can be read, so a component with a pattern character
   matches nothing. */
#include <glob.h>
#include <dirent.h>
#include <errno.h>
#include <fnmatch.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

struct state {
    glob_t *g;
    int flags;
    int (*errfunc)(const char *, int);
    char path[PATH_MAX];
};

static int is_dir(const char *path)
{
    struct stat st;

    return stat(path, &st) == 0 ? S_ISDIR(st.st_mode) : errno == EISDIR;
}

/* The name at s (the path built, or the pattern) joins the list. */
static int add(struct state *s, char *name)
{
    glob_t *g = s->g;
    size_t n = g->__gl_reserved + g->gl_pathc, i = strlen(name);
    char **v;

    if (s->flags & GLOB_MARK && name == s->path && i && i < PATH_MAX - 1 && name[i - 1] != '/' && is_dir(name)) {
        name[i] = '/';
        name[i + 1] = '\0';
    }
    if (!(v = realloc(g->gl_pathv, (n + 2) * sizeof *v)))
        return GLOB_NOSPACE;
    if (!g->gl_pathv)
        for (i = 0; i < n; i++)
            v[i] = 0;
    g->gl_pathv = v;
    v[n + 1] = 0;
    if (!(v[n] = strdup(name)))
        return GLOB_NOSPACE;
    g->gl_pathc++;
    return 0;
}

/* A directory that could not be opened or read: whether that ends the search. */
static int failed(struct state *s, const char *dir, int e)
{
    if (e == ENOMEM)
        return GLOB_NOSPACE;
    if (e == ENOENT || e == ENOTDIR)
        return 0;
    return (s->errfunc && s->errfunc(dir, e)) || s->flags & GLOB_ERR ? GLOB_ABORTED : 0;
}

/* The rest of the pattern, from pat, matched beneath the len characters of path already built. */
static int walk(struct state *s, size_t len, char *pat)
{
    int escape = !(s->flags & GLOB_NOESCAPE), magic = 0, r = 0, e, was;
    char *end, *p, c;
    const char *dir;
    DIR *d;
    struct dirent *de;
    size_t n;

    for (; *pat == '/'; pat++) {
        if (len + 1 >= PATH_MAX)
            return 0;
        s->path[len++] = '/';
    }
    s->path[len] = '\0';
    if (!*pat)
        return len && is_dir(s->path) ? add(s, s->path) : 0;
    for (end = pat; *end && *end != '/'; end++) {
        if (*end == '\\' && escape && end[1])
            end++;
        else if (*end == '*' || *end == '?' || *end == '[')
            magic = 1;
    }
    if (!magic) {
        struct stat st;

        for (p = pat; p < end; p++) {
            if (*p == '\\' && escape && p + 1 < end)
                p++;
            if (len + 1 >= PATH_MAX)
                return 0;
            s->path[len++] = *p;
        }
        s->path[len] = '\0';
        if (*end)
            return walk(s, len, end);
        return lstat(s->path, &st) == 0 || errno == EISDIR ? add(s, s->path) : 0;
    }
    dir = len ? s->path : ".";
    if (!(d = opendir(dir)))
        return failed(s, dir, errno);
    c = *end;
    *end = '\0';
    was = errno;
    for (;;) {
        errno = 0;
        if (!(de = readdir(d)))
            break;
        if (fnmatch(pat, de->d_name, FNM_PERIOD | (escape ? 0 : FNM_NOESCAPE)))
            continue;
        n = strlen(de->d_name);
        if (len + n >= PATH_MAX)
            continue;
        memcpy(s->path + len, de->d_name, n + 1);
        *end = c;
        r = c ? walk(s, len + n, end) : add(s, s->path);
        *end = '\0';
        if (r)
            break;
    }
    e = de ? 0 : errno;
    errno = was;
    *end = c;
    closedir(d);
    s->path[len] = '\0';
    if (e)
        r = failed(s, len ? s->path : ".", e);
    return r;
}

static int order(const void *a, const void *b)
{
    return strcoll(*(char *const *)a, *(char *const *)b);
}

int glob(const char *restrict pattern, int flags, int (*errfunc)(const char *, int), glob_t *restrict g)
{
    struct state s;
    char *copy;
    size_t first;
    int r, e = errno;

    if (!(flags & GLOB_APPEND)) {
        g->gl_pathc = 0;
        g->gl_pathv = 0;
        g->__gl_reserved = flags & GLOB_DOOFFS ? g->gl_offs : 0;
    }
    first = g->gl_pathc;
    s.g = g;
    s.flags = flags;
    s.errfunc = errfunc;
    if (!(copy = strdup(pattern))) {
        errno = e;
        return GLOB_NOSPACE;
    }
    r = walk(&s, 0, copy);
    if (!r && g->gl_pathc == first) {
        s.flags = 0;
        r = flags & GLOB_NOCHECK ? add(&s, copy) : GLOB_NOMATCH;
    }
    free(copy);
    if (!r && !(flags & GLOB_NOSORT))
        qsort(g->gl_pathv + g->__gl_reserved + first, g->gl_pathc - first, sizeof *g->gl_pathv, order);
    errno = e;
    return r;
}
