/* getppid: the id of the process's parent (POSIX.1-2024). The process has none — nothing made it and
   nothing waits for it — and answers 0, an id no process has. */
#include <unistd.h>

pid_t getppid(void)
{
    return 0;
}
