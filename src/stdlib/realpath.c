/* realpath: the absolute path of the file file_name names, with no ".", ".." or repeated slash in it
   (POSIX.1-2024 realpath, docs/libc.md § Paths). No file here is a symbolic link, so the path is made
   from the name alone: a relative name starts from getcwd's answer (which fails with ENOSYS until a
   port supplies it), each "." and empty component is dropped, each ".." takes the component before it
   (the root's parent being the root), which must be a directory — one stat answers EISDIR for, the
   only kind there is here; of a file it is ENOTDIR, of a missing name stat's error; then the file
   must be there, by stat. Written at resolved_name,
   PATH_MAX bytes, or with that null in PATH_MAX bytes from malloc the caller frees. Answers it, errno
   as it was; or a null pointer with errno EINVAL for a null file_name, ENOENT for an empty one,
   ENAMETOOLONG for a result past PATH_MAX - 1 characters, ENOTDIR for a name ending in a slash, "."
   or ".." that is a file, ENOMEM, getcwd's error or stat's (ENOENT for a missing file). A directory,
   which stat answers EISDIR for, is there. */
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

char *realpath(const char *restrict file_name, char *restrict resolved_name)
{
    char *out = resolved_name;
    const char *p;
    size_t n = 0, len;
    struct stat st;
    int e = errno, dir = 0;

    if (!file_name || !*file_name) {
        errno = file_name ? ENOENT : EINVAL;
        return NULL;
    }
    if (!out && !(out = malloc(PATH_MAX))) {
        errno = ENOMEM;
        return NULL;
    }
    if (*file_name != '/') {
        if (!getcwd(out, PATH_MAX))
            goto fail;
        n = strlen(out);
        if (n == 1)
            n = 0;
    }
    while (*file_name) {
        dir = *file_name == '/';
        while (*file_name == '/')
            file_name++;
        for (p = file_name; *p && *p != '/'; p++)
            ;
        len = (size_t)(p - file_name);
        if (len == 1 && file_name[0] == '.')
            dir = 1;
        else if (len == 2 && file_name[0] == '.' && file_name[1] == '.') {
            dir = 1;
            if (n) {
                out[n] = '\0';
                if (stat(out, &st) == 0) {
                    if (!S_ISDIR(st.st_mode)) {
                        errno = ENOTDIR;
                        goto fail;
                    }
                } else if (errno != EISDIR)
                    goto fail;
            }
            while (n && out[--n] != '/')
                ;
        } else if (len) {
            if (n + 1 + len >= PATH_MAX) {
                errno = ENAMETOOLONG;
                goto fail;
            }
            dir = 0;
            out[n++] = '/';
            memcpy(out + n, file_name, len);
            n += len;
        }
        file_name = p;
    }
    if (!n)
        out[n++] = '/';
    out[n] = '\0';
    if (stat(out, &st) == 0) {
        if (dir && !S_ISDIR(st.st_mode)) {
            errno = ENOTDIR;
            goto fail;
        }
    } else if (errno != EISDIR)
        goto fail;
    errno = e;
    return out;
fail:
    if (!resolved_name) {
        e = errno;
        free(out);
        errno = e;
    }
    return NULL;
}
