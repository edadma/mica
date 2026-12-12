/* The _time stub: the calendar time at the program's start (the host's, or the time the test names
   with YALIBC_TEST_TIME) and the whole seconds the cycle count has made since. A reading takes a
   cycle, as _clock's does, so a wait for a calendar time ends. */
#include "__port.h"
#include "host_sys.h"

long long _time(void)
{
    return __yalibc_host_sys_time() + (long long)(__yalibc_host_sys_clock() / __YALIBC_CYCLES_PER_SECOND);
}
