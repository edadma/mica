/* readdir_r: the next entry of the directory stream copied to *entry, the caller's (POSIX.1-2024
   readdir_r, obsolescent; docs/libc.md § Directories). Answers 0 with *result pointing at entry, or 0
   with *result null at the end of the directory, or the error number readdir would have set, *result
   null; errno is left as it was. */
#include <dirent.h>
#include <errno.h>
#include <string.h>

int readdir_r(DIR *restrict d, struct dirent *restrict entry, struct dirent **restrict result)
{
    int e = errno, r;
    struct dirent *p;

    errno = 0;
    p = readdir(d);
    r = p ? 0 : errno;
    errno = e;
    if (p)
        memcpy(entry, p, sizeof *entry);
    *result = p ? entry : 0;
    return r;
}
