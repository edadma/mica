// With descriptor 2 closed the message cannot be written: `fmtmsg` answers MM_NOMSG (1) for
// MM_PRINT, and MM_NOTOK (-1) where the console, which is never there, was asked for too
// (POSIX.1-2024 fmtmsg).
#include "test.h"
#include "text_prelude.h"
#include "posix_prelude.h"
#include <fmtmsg.h>
#include <unistd.h>
int main(void) {
    close(2);
    pd(fmtmsg(MM_PRINT, "l", MM_ERROR, "t", "a", "g"));
    pd(fmtmsg(MM_PRINT | MM_CONSOLE, "l", MM_ERROR, "t", "a", "g")); nl();
    return 0;
}
