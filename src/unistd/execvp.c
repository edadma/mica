/* execvp: execv with the file looked for along PATH (POSIX.1-2024). Nothing here loads a program, and
   no directory is searched: file is the path asked, with a slash or without. -1, the process as it
   was, with errno ENOENT for a file that names none or is empty, EACCES for a directory, and
   ENOEXEC for a file that is there — no format of program is recognised, and there is no command
   interpreter to give the file to. */
#include <unistd.h>
#include "__exec.h"

int execvp(const char *file, char *const argv[])
{
    (void)argv;
    return __yalibc_exec(file);
}
