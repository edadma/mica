/* execv: replaces the process's program with the file at path, its arguments an array
   (POSIX.1-2024). Nothing here loads a program: -1, the process as it was, with errno ENOENT for a
   path that names no file or is empty, EACCES for a directory, and ENOEXEC for a file that is
   there, no format of program being recognised. */
#include <unistd.h>
#include "__exec.h"

int execv(const char *path, char *const argv[])
{
    (void)argv;
    return __yalibc_exec(path);
}
