/* The _exit stub: the program ends with the status, nothing flushed. */
#include "__port.h"
#include "host_sys.h"

void _exit(int status)
{
    __yalibc_host_sys_exit(status);
    for (;;)
        ;
}
