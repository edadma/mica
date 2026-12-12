/* posix_dir/'s file tree: the program supplies what a port with directories supplies — open, close,
   lseek, stat, lstat, fstat's hook and posix_getdents — over a tree it names before including this, so
   the library's own C over them is what runs:

       static const char *const fs[] = { "f", "d/", "d/x", "l@", "k@d", 0 };

   Each name is a path from the working directory: a file, a directory (ending in a slash), or a
   symbolic link (name@target, the target a path from the working directory; with nothing after the @
   it names no file). "." is the working directory, and a path may start with "./". A directory holds
   "." and ".." before its files, in the tree's order, and gives them two entries a call. Serial
   numbers are the tree's index plus 2, the working directory's 1; the device is 1, or 2 for the paths
   starting with fs_far. Descriptors count from 40.

   fs_deny is a directory open refuses (EACCES); fs_hide a path whose status is refused (EACCES);
   fs_fail makes posix_getdents fail (EIO) once a descriptor has given that many entries; fs_open
   counts the descriptors open; fs_oflag is the last open's flags; fs_cwd, empty or a directory's name
   and a slash, is where the working directory lies beneath the tree's top, for a program that
   supplies chdir; eol ends a line with a '.'. */
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static const char *fs_deny, *fs_hide, *fs_far;
static int fs_fail = -1, fs_open, fs_oflag;
static struct { int used, node, pos, given; } fs_fd[8];
static char fs_cwd[64];

static void eol(void) { putchar('.'); nl(); }

/* The length of a tree name without its slash or its link's target. */
static size_t fs_len(int i)
{
    const char *at = strchr(fs[i], '@');
    size_t n = at ? (size_t)(at - fs[i]) : strlen(fs[i]);

    return n && fs[i][n - 1] == '/' ? n - 1 : n;
}

static int fs_is_dir(int i) { return i == -1 || (!strchr(fs[i], '@') && fs[i][strlen(fs[i]) - 1] == '/'); }

/* The tree's index of path from the tree's top, -1 for the top, -2 where it names nothing. */
static int fs_at(const char *path, int follow)
{
    const char *at;
    size_t n;
    int i, here = 0;

    while (path[0] == '.' && path[1] == '/') { path += 2; here = 1; }
    n = strlen(path);
    while (n && path[n - 1] == '/') n--;
    if (!n) return here ? -1 : -2;
    if (n == 1 && path[0] == '.') return -1;
    for (i = 0; fs[i]; i++)
        if (fs_len(i) == n && !memcmp(fs[i], path, n)) {
            at = strchr(fs[i], '@');
            if (at && follow) return at[1] ? fs_at(at + 1, 1) : -2;
            return i;
        }
    return -2;
}

/* The same of a path from the working directory, fs_cwd beneath the top. */
static int fs_find(const char *path, int follow)
{
    char full[96];

    if (!fs_cwd[0]) return fs_at(path, follow);
    strcpy(full, fs_cwd);
    if (strcmp(path, ".")) strcat(full, path);
    return fs_at(full, follow);
}

static int fs_status(const char *path, struct stat *st, int follow)
{
    int i = fs_find(path, follow);

    if (fs_hide && !strcmp(path, fs_hide)) { errno = EACCES; return -1; }
    if (i == -2) { errno = ENOENT; return -1; }
    memset(st, 0, sizeof *st);
    st->st_dev = i >= 0 && fs_far && !strncmp(fs[i], fs_far, strlen(fs_far)) ? 2 : 1;
    st->st_ino = (ino_t)(i + 2);
    st->st_mode = fs_is_dir(i) ? S_IFDIR | 0755 : strchr(fs[i], '@') ? S_IFLNK | 0777 : S_IFREG | 0644;
    st->st_nlink = 1;
    return 0;
}

int stat(const char *restrict path, struct stat *restrict st) { return fs_status(path, st, 1); }
int lstat(const char *restrict path, struct stat *restrict st) { return fs_status(path, st, 0); }

int open(const char *path, int oflag, ...)
{
    int i = fs_find(path, 1), k;

    fs_oflag = oflag;
    if (i == -2) { errno = ENOENT; return -1; }
    if (fs_deny && !strcmp(path, fs_deny)) { errno = EACCES; return -1; }
    if (oflag & O_DIRECTORY && !fs_is_dir(i)) { errno = ENOTDIR; return -1; }
    for (k = 0; k < 8 && fs_fd[k].used; k++) ;
    if (k == 8) { errno = EMFILE; return -1; }
    fs_fd[k].used = 1; fs_fd[k].node = i; fs_fd[k].pos = 0; fs_fd[k].given = 0;
    fs_open++;
    return 40 + k;
}

static int fs_slot(int fd) { return fd >= 40 && fd < 48 && fs_fd[fd - 40].used ? fd - 40 : -1; }

int close(int fd)
{
    int k = fs_slot(fd);

    if (k < 0) { errno = EBADF; return -1; }
    fs_fd[k].used = 0;
    fs_open--;
    return 0;
}

off_t lseek(int fd, off_t offset, int whence)
{
    int k = fs_slot(fd);

    if (k < 0 || whence != SEEK_SET) { errno = EBADF; return -1; }
    fs_fd[k].pos = (int)offset;
    return offset;
}

int __yalibc_fstat(int fd, struct stat *st)
{
    int k = fs_slot(fd);

    if (k < 0) return EBADF;
    memset(st, 0, sizeof *st);
    st->st_mode = fs_is_dir(fs_fd[k].node) ? S_IFDIR | 0755 : S_IFREG | 0644;
    return 0;
}

/* Whether tree name i lies in directory dir itself. */
static int fs_in(int dir, int i)
{
    size_t d = dir < 0 ? 0 : fs_len(dir) + 1, n = fs_len(i);

    if (dir >= 0 && (n <= d || memcmp(fs[i], fs[dir], d - 1) || fs[i][d - 1] != '/')) return 0;
    return !memchr(fs[i] + d, '/', n - d);
}

ssize_t posix_getdents(int fd, void *buf, size_t nbyte, int flags)
{
    int k = fs_slot(fd), dir, i, count = 0;
    size_t used = 0, n, rec, d;
    const char *name;
    struct posix_dent *e;

    (void)flags;
    if (k < 0) { errno = EBADF; return -1; }
    dir = fs_fd[k].node;
    if (!fs_is_dir(dir)) { errno = ENOTDIR; return -1; }
    if (fs_fail >= 0 && fs_fd[k].given >= fs_fail) { errno = EIO; return -1; }
    while (count < 2) {
        if (fs_fd[k].pos < 2) {
            name = fs_fd[k].pos ? ".." : ".";
            n = strlen(name);
            i = dir;
        } else {
            while (fs[fs_fd[k].pos - 2] && !fs_in(dir, fs_fd[k].pos - 2)) fs_fd[k].pos++;
            i = fs_fd[k].pos - 2;
            if (!fs[i]) break;
            d = dir < 0 ? 0 : fs_len(dir) + 1;
            name = fs[i] + d;
            n = fs_len(i) - d;
        }
        rec = (offsetof(struct posix_dent, d_name) + n + 1 + sizeof(ino_t) - 1) & ~(sizeof(ino_t) - 1);
        if (used + rec > nbyte) break;
        e = (struct posix_dent *)((char *)buf + used);
        e->d_ino = (ino_t)(i + 2);
        e->d_reclen = (reclen_t)rec;
        e->d_type = fs_fd[k].pos < 2 || fs_is_dir(i) ? DT_DIR : strchr(fs[i], '@') ? DT_LNK : DT_REG;
        memcpy(e->d_name, name, n);
        e->d_name[n] = '\0';
        used += rec;
        fs_fd[k].pos++;
        fs_fd[k].given++;
        count++;
    }
    return (ssize_t)used;
}
