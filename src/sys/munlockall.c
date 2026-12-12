/* munlockall: lets every page of the process be paged out again (POSIX.1-2024). None ever is; it
   answers 0. */
#include <sys/mman.h>

int munlockall(void)
{
    return 0;
}
