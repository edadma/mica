/* confstr: the string a _CS_ name stands for (POSIX.1-2024 confstr, docs/libc.md § Configuration),
   copied into buf, cut to len - 1 bytes and a null where it is longer; nothing is copied where len is
   0. Answers the bytes the whole string takes with its null. _CS_PATH is "/bin:/usr/bin"; the threads
   flags and the environment are "" (none is needed), and so is the list of width-restricted
   environments; a programming environment's flags have no value, none being supported (int is
   narrower than ILP32's), and answer 0 with errno unchanged. A name of no string answers 0 with errno
   EINVAL. */
#include <unistd.h>
#include <errno.h>

/* The string for name n is strings[n - 1]; a null pointer where it has no value. */
static const char *const strings[_CS_V7_ENV] = {
    [_CS_PATH - 1] = "/bin:/usr/bin",
    [_CS_POSIX_V8_THREADS_CFLAGS - 1] = "",
    [_CS_POSIX_V8_THREADS_LDFLAGS - 1] = "",
    [_CS_POSIX_V8_WIDTH_RESTRICTED_ENVS - 1] = "",
    [_CS_V8_ENV - 1] = "",
    [_CS_POSIX_V7_THREADS_CFLAGS - 1] = "",
    [_CS_POSIX_V7_THREADS_LDFLAGS - 1] = "",
    [_CS_POSIX_V7_WIDTH_RESTRICTED_ENVS - 1] = "",
    [_CS_V7_ENV - 1] = "",
};

size_t confstr(int name, char *buf, size_t len)
{
    const char *s;
    size_t n = 0;

    if (name < 1 || name > _CS_V7_ENV) {
        errno = EINVAL;
        return 0;
    }
    s = strings[name - 1];
    if (!s) return 0;
    while (s[n]) n++;
    if (len > 0) {
        size_t i, m = n < len ? n : len - 1;

        for (i = 0; i < m; i++) buf[i] = s[i];
        buf[m] = '\0';
    }
    return n + 1;
}
