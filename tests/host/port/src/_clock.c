/* The _clock stub: cycles, __YALIBC_CYCLES_PER_SECOND of them a second, one for each reading the
   program has taken of its clock or its calendar time. It is not the host's time: a program prints
   the same on every run, and no two readings are equal. */
#include "__port.h"
#include "host_sys.h"

unsigned long long _clock(void)
{
    return __yalibc_host_sys_clock();
}
