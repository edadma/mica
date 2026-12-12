/* The _clock stub: the nanoseconds since the program started, on the host's monotonic clock. */
#include "__port.h"
#include "host_sys.h"

unsigned long long _clock(void)
{
    return __yalibc_host_sys_clock();
}
