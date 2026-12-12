/* The _abort stub: the program ends with status 134, 128 + SIGABRT, as a shell reports a program
   ended by that signal. */
#include "__port.h"
#include "host_sys.h"

void _abort(void)
{
    __yalibc_host_sys_exit(134);
    for (;;)
        ;
}
