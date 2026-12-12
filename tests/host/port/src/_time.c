/* The _time stub: the host's calendar time, or the time the test names (YALIBC_TEST_TIME). */
#include "__port.h"
#include "host_sys.h"

long long _time(void)
{
    return __yalibc_host_sys_time();
}
