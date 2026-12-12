/* setlogmask: sets the mask of priorities syslog logs — bit LOG_MASK(p) for the priority p — and
   answers the mask before; a maskpri of 0 leaves it as it was (POSIX.1-2024 setlogmask). */
#include <syslog.h>
#include "__syslog.h"

int setlogmask(int maskpri)
{
    int before = __yalibc_log.mask;

    if (maskpri)
        __yalibc_log.mask = maskpri;
    return before;
}
