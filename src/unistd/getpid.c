/* getpid: the process's id, 1 — the one process there is (POSIX.1-2024; README.md § Porting: a port
   with processes replaces it with the family that shares the id). */
#include <unistd.h>

pid_t getpid(void)
{
    return 1;
}
