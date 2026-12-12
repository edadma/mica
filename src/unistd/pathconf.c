/* pathconf: the value of a pathname variable for the file at path (POSIX.1-2024 fpathconf, docs/libc.md
   § Configuration) — the same for every file (__yalibc_pathconf). A name of no variable answers -1
   with errno EINVAL; a path stat cannot reach answers -1 with stat's errno (ENOENT, ENOTDIR,
   ENAMETOOLONG, the sandbox's refusals). */
#include <unistd.h>
#include <errno.h>
#include <sys/stat.h>

long __yalibc_pathconf(int name);

long pathconf(const char *path, int name)
{
    struct stat st;
    long value = __yalibc_pathconf(name);

    if (value == -2) {
        errno = EINVAL;
        return -1;
    }
    if (stat(path, &st) != 0) return -1;
    return value;
}
