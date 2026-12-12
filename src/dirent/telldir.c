/* telldir: where the directory stream stands, for seekdir (POSIX.1-2024 telldir): how many entries have been read since the stream's first. */
#include <dirent.h>
#include "__dir.h"

long telldir(DIR *d)
{
    return d->loc;
}
