/* dirname: the directory holding path's last component — path cut by a NUL after the '/'s ending
   the component before, those '/'s dropped but for a leading one (POSIX.1-2024 dirname). Trailing
   '/'s are not part of the last component. "/" for a path of '/'s alone, "//" among them, or one
   whose directory is the root; "." for a null pointer, an empty string or a path with no '/'. */
#include <libgen.h>

char *dirname(char *path)
{
    char *e;

    if (!path || !*path)
        return ".";
    for (e = path; *e; e++)
        ;
    /* The trailing '/'s, then the last component, then the '/'s before it. */
    while (e > path && e[-1] == '/')
        e--;
    if (e == path)
        return "/";
    while (e > path && e[-1] != '/')
        e--;
    if (e == path)
        return ".";
    while (e > path && e[-1] == '/')
        e--;
    if (e == path)
        return "/";
    *e = '\0';
    return path;
}
