/* nftw: the file tree at path walked, fn called for each file with its path, its status, what it is
   and where the walk stands (POSIX.1-2024 nftw, docs/libc.md § Directories). A directory is reported
   before its files (FTW_D), or after them with FTW_DEPTH (FTW_DP); one that cannot be opened is
   reported FTW_DNR and not entered. A file whose status is refused (EACCES) is FTW_NS, its status not
   given; a symbolic link is FTW_SL with FTW_PHYS, which asks lstat, and without it the file it names,
   or FTW_SLN where it names none; anything else is FTW_F. "." and ".." are not visited. Trailing
   slashes of path are dropped.

   flags: FTW_MOUNT passes over every file on another device than path's; FTW_XDEV reports a directory
   on another device and does not enter it; FTW_CHDIR makes the directory holding each file the
   working directory while the file is reported — every status and directory is then asked by the name
   path + base — and puts the working directory back at the end, so it needs getcwd and chdir and
   fails as they do. Without FTW_PHYS a directory that is one of those it lies beneath, by device and
   serial number, is passed over; a serial number of 0 tells nothing and is not compared.

   Each directory's names are read whole and the directory closed before any is visited, so the walk
   holds one descriptor however deep it goes, within any fd_limit.

   Answers 0 when the walk ends; the first non-zero answer of fn, which ends it; or -1 with errno set:
   EINVAL for an fd_limit under 1, ENAMETOOLONG for a path past PATH_MAX - 1 characters, the error of
   a status asked (ENOENT for a path that is not there), of getcwd or chdir, of reading a directory,
   EMFILE, ENFILE or ENOMEM.

   A directory is a file whose status says so, or one stat answers EISDIR for, as the core's does:
   its status is then all zeros but the type. Over the core's posix_getdents no directory can be read,
   so each is FTW_DNR, and the walk of a file visits that file. */
#include <ftw.h>
#include <dirent.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

struct state {
    int (*fn)(const char *, const struct stat *, int, struct FTW *);
    int flags;
    dev_t dev;
    const char *cwd;
    char path[PATH_MAX];
};

/* The directories a file lies beneath, nearest first. */
struct above {
    struct above *up;
    dev_t dev;
    ino_t ino;
};

/* The working directory made the one that holds the file whose name starts at path + base. */
static int go(struct state *s, size_t base)
{
    size_t n = base > 1 ? base - 1 : 1;
    char c;
    int r;

    if (chdir(s->cwd) == -1)
        return -1;
    if (!base)
        return 0;
    c = s->path[n];
    s->path[n] = '\0';
    r = chdir(s->path);
    s->path[n] = c;
    return r;
}

static int visit(struct state *s, size_t len, size_t base, int level, struct above *up)
{
    const char *name = s->flags & FTW_CHDIR ? s->path + base : s->path;
    struct stat st;
    struct FTW f;
    struct above me, *u;
    struct dirent *de;
    DIR *d;
    char *names = 0, *grown;
    size_t used = 0, n = 0, i, at;
    int type, r = 0, e, was;

    f.base = (int)base;
    f.level = level;
    if (s->flags & FTW_CHDIR && go(s, base) == -1)
        return -1;
    if ((s->flags & FTW_PHYS ? lstat : stat)(name, &st) == 0)
        type = S_ISDIR(st.st_mode) ? FTW_D : S_ISLNK(st.st_mode) ? FTW_SL : FTW_F;
    else if (errno == EISDIR) {
        memset(&st, 0, sizeof st);
        st.st_mode = S_IFDIR;
        type = FTW_D;
    } else if (errno == EACCES)
        type = FTW_NS;
    else if (!(s->flags & FTW_PHYS) && lstat(name, &st) == 0)
        type = FTW_SLN;
    else
        return -1;
    if (!level)
        s->dev = st.st_dev;
    else if (s->flags & FTW_MOUNT && type != FTW_NS && st.st_dev != s->dev)
        return 0;
    if (type != FTW_D)
        return s->fn(s->path, &st, type, &f);
    if (!(s->flags & FTW_PHYS) && st.st_ino)
        for (u = up; u; u = u->up)
            if (u->ino == st.st_ino && u->dev == st.st_dev)
                return 0;
    if (!(s->flags & FTW_XDEV) || st.st_dev == s->dev) {
        if (!(d = opendir(name))) {
            if (errno == EMFILE || errno == ENFILE || errno == ENOMEM)
                return -1;
            type = FTW_DNR;
        } else {
            was = errno;
            for (;;) {
                errno = 0;
                if (!(de = readdir(d)))
                    break;
                if (de->d_name[0] == '.' && (!de->d_name[1] || (de->d_name[1] == '.' && !de->d_name[2])))
                    continue;
                n = strlen(de->d_name) + 1;
                if (!(grown = realloc(names, used + n)))
                    break;
                names = grown;
                memcpy(names + used, de->d_name, n);
                used += n;
            }
            e = errno;
            closedir(d);
            if (e) {
                free(names);
                errno = e;
                return -1;
            }
            errno = was;
        }
    }
    if (type == FTW_DNR || !(s->flags & FTW_DEPTH))
        r = s->fn(s->path, &st, type, &f);
    me.up = up;
    me.dev = st.st_dev;
    me.ino = st.st_ino;
    for (i = 0; !r && i < used; i += n) {
        n = strlen(names + i) + 1;
        at = len + (s->path[len - 1] != '/');
        if (at + n > PATH_MAX) {
            errno = ENAMETOOLONG;
            r = -1;
            break;
        }
        s->path[at - 1] = '/';
        memcpy(s->path + at, names + i, n);
        r = visit(s, at + n - 1, at, level + 1, &me);
    }
    free(names);
    s->path[len] = '\0';
    if (r || type == FTW_DNR || !(s->flags & FTW_DEPTH))
        return r;
    if (s->flags & FTW_CHDIR && go(s, base) == -1)
        return -1;
    return s->fn(s->path, &st, FTW_DP, &f);
}

int nftw(const char *path, int (*fn)(const char *, const struct stat *, int, struct FTW *), int fd_limit, int flags)
{
    struct state s;
    char cwd[PATH_MAX];
    size_t len = strlen(path), base;
    int r, e;

    if (fd_limit < 1) {
        errno = EINVAL;
        return -1;
    }
    if (len >= PATH_MAX) {
        errno = ENAMETOOLONG;
        return -1;
    }
    memcpy(s.path, path, len + 1);
    while (len > 1 && s.path[len - 1] == '/')
        s.path[--len] = '\0';
    for (base = len; base && s.path[base - 1] != '/'; base--)
        ;
    if (base == len)
        base = 0;
    s.fn = fn;
    s.flags = flags;
    s.cwd = 0;
    if (flags & FTW_CHDIR) {
        if (!getcwd(cwd, sizeof cwd))
            return -1;
        s.cwd = cwd;
    }
    r = visit(&s, len, base, 0, 0);
    if (s.cwd) {
        e = errno;
        if (chdir(cwd) == -1 && !r)
            r = -1;
        else
            errno = e;
    }
    return r;
}
