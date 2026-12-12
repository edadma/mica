/* alphasort: two directory entries ordered by their names as strcoll orders them, for scandir
   (POSIX.1-2024 alphasort, docs/libc.md § Directories). */
#include <dirent.h>
#include <string.h>

int alphasort(const struct dirent **a, const struct dirent **b)
{
    return strcoll((*a)->d_name, (*b)->d_name);
}
