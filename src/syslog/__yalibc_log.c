/* __yalibc_log: the log's settings as they are before openlog and setlogmask change them
   (src/internal/__syslog.h): no ident, no options, the facility LOG_USER, every priority logged. */
#include <syslog.h>
#include "__syslog.h"

struct __yalibc_log __yalibc_log = {0, 0, LOG_USER, LOG_UPTO(LOG_DEBUG)};
