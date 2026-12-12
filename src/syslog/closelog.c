/* closelog: closes the descriptors openlog and syslog opened (POSIX.1-2024 closelog). They open
   none, there being no logger, so it does nothing; openlog's settings stay. */
#include <syslog.h>

void closelog(void)
{
}
