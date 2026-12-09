/* basename: the last component of path, its trailing '/'s overwritten by a NUL; "/" for a path of
   '/'s alone, "//" among them; "." for a null pointer or an empty string (POSIX.1-2024 basename). */
#include <libgen.h>

char *basename(char *path)
{
    char *e, *b;

    if (!path || !*path)
        return ".";
    for (e = path; *e; e++)
        ;
    while (e > path && e[-1] == '/')
        e--;
    if (e == path)
        return "/";
    *e = '\0';
    for (b = e; b > path && b[-1] != '/'; b--)
        ;
    return b;
}
